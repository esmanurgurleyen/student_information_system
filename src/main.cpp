#include "student_repository.hpp"
#include "validation.hpp"

#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using Options = std::map<std::string, std::string>;

void print_usage(std::ostream& output) {
    output << "Student Information System\n"
           << "Usage:\n"
           << "  sis add --id ID --name NAME --surname SURNAME --dept DEPT --email EMAIL\n"
           << "  sis list\n"
           << "  sis update --id ID [--name NAME] [--surname SURNAME] "
              "[--dept DEPT] [--email EMAIL]\n"
           << "  sis delete --id ID\n";
}

Options parse_options(int argc, char* argv[], int first_option) {
    Options options;
    for (int index = first_option; index < argc; ++index) {
        const std::string key = argv[index];
        if (key.size() < 3 || key.substr(0, 2) != "--") {
            throw std::invalid_argument("expected an option beginning with --");
        }
        if (index + 1 >= argc) {
            throw std::invalid_argument("missing value for " + key);
        }
        if (!options.emplace(key, argv[++index]).second) {
            throw std::invalid_argument("option specified more than once: " + key);
        }
    }
    return options;
}

std::string required_option(const Options& options, const std::string& key) {
    const auto iterator = options.find(key);
    if (iterator == options.end()) {
        throw std::invalid_argument("required option missing: " + key);
    }
    return iterator->second;
}

void reject_unknown_options(const Options& options,
                            const std::vector<std::string>& allowed) {
    for (const auto& option : options) {
        bool found = false;
        for (const auto& allowed_option : allowed) {
            if (option.first == allowed_option) {
                found = true;
                break;
            }
        }
        if (!found) {
            throw std::invalid_argument("unknown option: " + option.first);
        }
    }
}

int run_command(int argc, char* argv[]) {
    if (argc < 2 || std::string(argv[1]) == "--help" ||
        std::string(argv[1]) == "-h") {
        print_usage(std::cout);
        return argc < 2 ? 1 : 0;
    }

    const std::string command = argv[1];
    const Options options = parse_options(argc, argv, 2);

    if (command == "add") {
        reject_unknown_options(options, {"--id", "--name", "--surname", "--dept", "--email"});
        const Student student{
            parse_student_id(required_option(options, "--id")),
            validate_text(required_option(options, "--name"), "name"),
            validate_text(required_option(options, "--surname"), "surname"),
            validate_text(required_option(options, "--dept"), "department"),
            validate_email(required_option(options, "--email"))};
        StudentRepository repository(build_connection_string());
        repository.initialize_schema();
        repository.add_student(student);
        std::cout << "[INFO] Student " << student.id << " added.\n";
        return 0;
    }

    if (command == "list") {
        if (!options.empty()) {
            throw std::invalid_argument("list does not accept options");
        }
        StudentRepository repository(build_connection_string());
        repository.initialize_schema();
        const auto students = repository.list_students();
        if (students.empty()) {
            std::cout << "No students found.\n";
            return 0;
        }
        std::cout << "ID\tName\tSurname\tDepartment\tEmail\n";
        for (const auto& student : students) {
            std::cout << student.id << '\t' << student.name << '\t'
                      << student.surname << '\t' << student.department << '\t'
                      << student.email << '\n';
        }
        return 0;
    }

    if (command == "update") {
        reject_unknown_options(options, {"--id", "--name", "--surname", "--dept", "--email"});
        StudentUpdate update;
        if (options.count("--name")) {
            update.name = validate_text(options.at("--name"), "name");
        }
        if (options.count("--surname")) {
            update.surname = validate_text(options.at("--surname"), "surname");
        }
        if (options.count("--dept")) {
            update.department = validate_text(options.at("--dept"), "department");
        }
        if (options.count("--email")) {
            update.email = validate_email(options.at("--email"));
        }
        validate_student_update(update);
        const int id = parse_student_id(required_option(options, "--id"));
        StudentRepository repository(build_connection_string());
        repository.initialize_schema();
        if (!repository.update_student(id, update)) {
            throw std::runtime_error("student not found: " + std::to_string(id));
        }
        std::cout << "[INFO] Student " << id << " updated.\n";
        return 0;
    }

    if (command == "delete") {
        reject_unknown_options(options, {"--id"});
        const int id = parse_student_id(required_option(options, "--id"));
        StudentRepository repository(build_connection_string());
        repository.initialize_schema();
        if (!repository.delete_student(id)) {
            throw std::runtime_error("student not found: " + std::to_string(id));
        }
        std::cout << "[INFO] Student " << id << " deleted.\n";
        return 0;
    }

    throw std::invalid_argument("unknown command: " + command);
}
}  // namespace

int main(int argc, char* argv[]) {
    try {
        return run_command(argc, argv);
    } catch (const pqxx::sql_error& error) {
        std::cerr << "[ERROR] Database query failed: " << error.what() << '\n';
        return 1;
    } catch (const pqxx::broken_connection& error) {
        std::cerr << "[ERROR] Database connection failed: " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "[ERROR] " << error.what() << '\n';
        return 1;
    }
}
