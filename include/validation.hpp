#pragma once

#include "student.hpp"

#include <string>

int parse_student_id(const std::string& value);
std::string validate_text(const std::string& value, const std::string& field);
std::string validate_email(const std::string& value);
void validate_student(const Student& student);
void validate_student_update(const StudentUpdate& update);
