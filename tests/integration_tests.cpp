#include "student_repository.hpp"

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    try {
        StudentRepository repository(build_connection_string());
        repository.initialize_schema();

        const auto ticks = std::chrono::steady_clock::now().time_since_epoch().count();
        const int id = 1000000000 + static_cast<int>(ticks % 1000000000);
        const Student student{
            id, "Integration", "Test", "SIS", "sis-test-" + std::to_string(id) + "@example.edu"};

        repository.add_student(student);

        bool found = false;
        for (const auto& saved : repository.list_students()) {
            if (saved.id == id && saved.email == student.email) {
                found = true;
                break;
            }
        }
        if (!found) {
            throw std::runtime_error("inserted student was not returned by list");
        }

        bool duplicate_rejected = false;
        try {
            repository.add_student(Student{
                id + 1, "Duplicate", "Email", "SIS", student.email});
        } catch (const pqxx::sql_error&) {
            duplicate_rejected = true;
        }
        if (!duplicate_rejected || repository.delete_student(id + 1)) {
            throw std::runtime_error("duplicate email was not rejected cleanly");
        }

        StudentUpdate update;
        update.name = "Updated Integration";
        update.department = "Systems";
        if (!repository.update_student(id, update)) {
            throw std::runtime_error("update did not affect the inserted student");
        }

        found = false;
        for (const auto& saved : repository.list_students()) {
            if (saved.id == id) {
                found = saved.name == "Updated Integration" &&
                        saved.department == "Systems";
                break;
            }
        }
        if (!found) {
            throw std::runtime_error("updated student values were not persisted");
        }

        if (repository.update_student(id + 2, update)) {
            throw std::runtime_error("update reported success for a missing student");
        }

        if (!repository.delete_student(id) || repository.delete_student(id)) {
            throw std::runtime_error("delete did not report the expected affected rows");
        }

        std::cout << "PostgreSQL integration checks passed.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Integration test failed: " << error.what() << '\n';
        return 1;
    }
}
