#include "validation.hpp"

#include <cctype>
#include <charconv>
#include <regex>
#include <stdexcept>

namespace {
constexpr std::size_t kMaxTextLength = 100;
constexpr std::size_t kMaxEmailLength = 254;

std::string trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\n\r\f\v");
    if (first == std::string::npos) {
        return {};
    }
    const auto last = value.find_last_not_of(" \t\n\r\f\v");
    return value.substr(first, last - first + 1);
}
}  // namespace

int parse_student_id(const std::string& value) {
    int id = 0;
    const auto result = std::from_chars(value.data(), value.data() + value.size(), id);
    if (result.ec != std::errc{} || result.ptr != value.data() + value.size() || id <= 0) {
        throw std::invalid_argument("student ID must be a positive integer");
    }
    return id;
}

std::string validate_text(const std::string& value, const std::string& field) {
    const std::string normalized = trim(value);
    if (normalized.empty()) {
        throw std::invalid_argument(field + " must not be empty");
    }
    if (normalized.size() > kMaxTextLength) {
        throw std::invalid_argument(field + " must be at most 100 characters");
    }
    return normalized;
}

std::string validate_email(const std::string& value) {
    const std::string normalized = trim(value);
    static const std::regex pattern(
        R"(^[A-Za-z0-9.!#$%&'*+/=?^_`{|}~-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,}$)");
    if (normalized.size() > kMaxEmailLength ||
        !std::regex_match(normalized, pattern)) {
        throw std::invalid_argument("email address is invalid");
    }
    return normalized;
}

void validate_student(const Student& student) {
    if (student.id <= 0) {
        throw std::invalid_argument("student ID must be a positive integer");
    }
    validate_text(student.name, "name");
    validate_text(student.surname, "surname");
    validate_text(student.department, "department");
    validate_email(student.email);
}

void validate_student_update(const StudentUpdate& update) {
    if (!update.name && !update.surname && !update.department && !update.email) {
        throw std::invalid_argument("provide at least one field to update");
    }
    if (update.name) {
        validate_text(*update.name, "name");
    }
    if (update.surname) {
        validate_text(*update.surname, "surname");
    }
    if (update.department) {
        validate_text(*update.department, "department");
    }
    if (update.email) {
        validate_email(*update.email);
    }
}
