#include "student_repository.hpp"

#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
std::string quote_connection_value(const std::string& value) {
    std::string quoted = "'";
    for (const char character : value) {
        if (character == '\\' || character == '\'') {
            quoted += '\\';
        }
        quoted += character;
    }
    quoted += '\'';
    return quoted;
}

std::string environment_value(const char* key, const char* fallback) {
    const char* value = std::getenv(key);
    return value == nullptr ? fallback : value;
}
}  // namespace

StudentRepository::StudentRepository(const std::string& connection_string)
    : connection_(connection_string) {}

void StudentRepository::initialize_schema() {
    pqxx::work transaction(connection_);
    transaction.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY CHECK (id > 0), "
        "name VARCHAR(100) NOT NULL, "
        "surname VARCHAR(100) NOT NULL, "
        "department VARCHAR(100) NOT NULL, "
        "email VARCHAR(254) NOT NULL UNIQUE)");
    transaction.commit();
}

void StudentRepository::add_student(const Student& student) {
    pqxx::work transaction(connection_);
    transaction.exec_params(
        "INSERT INTO students (id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id, student.name, student.surname, student.department, student.email);
    transaction.commit();
}

std::vector<Student> StudentRepository::list_students() {
    pqxx::read_transaction transaction(connection_);
    const auto rows = transaction.exec(
        "SELECT id, name, surname, department, email FROM students ORDER BY id");
    std::vector<Student> students;
    students.reserve(rows.size());
    for (const auto& row : rows) {
        students.push_back(Student{
            row["id"].as<int>(),
            row["name"].as<std::string>(),
            row["surname"].as<std::string>(),
            row["department"].as<std::string>(),
            row["email"].as<std::string>()});
    }
    transaction.commit();
    return students;
}

bool StudentRepository::update_student(int id, const StudentUpdate& update) {
    std::ostringstream query;
    query << "UPDATE students SET ";
    std::vector<std::string> assignments;
    std::vector<std::string> values;

    const auto append = [&assignments, &values](const char* column,
                                                 const std::string& value) {
        assignments.emplace_back(column);
        values.push_back(value);
    };
    if (update.name) {
        append("name", *update.name);
    }
    if (update.surname) {
        append("surname", *update.surname);
    }
    if (update.department) {
        append("department", *update.department);
    }
    if (update.email) {
        append("email", *update.email);
    }
    if (assignments.empty()) {
        throw std::invalid_argument("provide at least one field to update");
    }

    for (std::size_t index = 0; index < assignments.size(); ++index) {
        if (index != 0) {
            query << ", ";
        }
        query << assignments[index] << " = $" << index + 1;
    }
    query << " WHERE id = $" << assignments.size() + 1;

    pqxx::work transaction(connection_);
    pqxx::result result;
    switch (values.size()) {
        case 1:
            result = transaction.exec_params(query.str(), values[0], id);
            break;
        case 2:
            result = transaction.exec_params(query.str(), values[0], values[1], id);
            break;
        case 3:
            result = transaction.exec_params(query.str(), values[0], values[1], values[2], id);
            break;
        case 4:
            result = transaction.exec_params(
                query.str(), values[0], values[1], values[2], values[3], id);
            break;
        default:
            throw std::logic_error("unexpected number of update fields");
    }
    transaction.commit();
    return result.affected_rows() == 1;
}

bool StudentRepository::delete_student(int id) {
    pqxx::work transaction(connection_);
    const auto result =
        transaction.exec_params("DELETE FROM students WHERE id = $1", id);
    transaction.commit();
    return result.affected_rows() == 1;
}

std::string build_connection_string() {
    std::ostringstream connection_string;
    connection_string << "host=" << quote_connection_value(
                             environment_value("POSTGRES_HOST", "localhost"))
                      << " port=" << quote_connection_value(
                             environment_value("POSTGRES_PORT", "5432"))
                      << " dbname=" << quote_connection_value(
                             environment_value("POSTGRES_DB", "sis_db"))
                      << " user=" << quote_connection_value(
                             environment_value("POSTGRES_USER", "sis_user"))
                      << " password=" << quote_connection_value(
                             environment_value("POSTGRES_PASSWORD", ""));
    return connection_string.str();
}
