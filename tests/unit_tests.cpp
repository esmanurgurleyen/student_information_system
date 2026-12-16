#include "validation.hpp"

#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
int checks = 0;

void check(bool condition, const std::string& message) {
    ++checks;
    if (!condition) {
        throw std::runtime_error("FAILED: " + message);
    }
}

void check_invalid(const std::function<void()>& operation,
                   const std::string& message) {
    bool threw = false;
    try {
        operation();
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    check(threw, message);
}
}  // namespace

int main() {
    try {
        check(parse_student_id("1001") == 1001, "parses a positive student ID");
        check_invalid([] { parse_student_id("0"); }, "rejects zero ID");
        check_invalid([] { parse_student_id("-3"); }, "rejects negative ID");
        check_invalid([] { parse_student_id("12abc"); }, "rejects malformed ID");
        check(validate_text("  Ada  ", "name") == "Ada", "trims text input");
        check_invalid([] { validate_text("  ", "name"); }, "rejects blank text");
        check_invalid(
            [] { validate_text(std::string(101, 'a'), "name"); },
            "rejects text exceeding the database limit");
        check(validate_email("ada@example.edu") == "ada@example.edu",
              "accepts a valid email address");
        check_invalid([] { validate_email("not-an-email"); }, "rejects malformed email");
        check_invalid([] { validate_email("ada@example"); }, "requires an email domain suffix");
        check_invalid([] { validate_student_update(StudentUpdate{}); },
                      "requires at least one update field");

        StudentUpdate valid_update;
        valid_update.department = "Computer Science";
        validate_student_update(valid_update);

        std::cout << "Passed " << checks << " validation checks.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
