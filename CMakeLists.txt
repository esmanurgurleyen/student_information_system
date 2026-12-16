cmake_minimum_required(VERSION 3.16)
project(StudentInformationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_library(sis_core
    src/student_repository.cpp
    src/validation.cpp
)
target_include_directories(sis_core PUBLIC include)
target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(sis_unit_tests tests/unit_tests.cpp)
    target_link_libraries(sis_unit_tests PRIVATE sis_core)
    add_test(NAME unit COMMAND sis_unit_tests)

    option(SIS_ENABLE_INTEGRATION_TESTS "Build PostgreSQL integration tests" OFF)
    if(SIS_ENABLE_INTEGRATION_TESTS)
        add_executable(sis_integration_tests tests/integration_tests.cpp)
        target_link_libraries(sis_integration_tests PRIVATE sis_core)
        add_test(NAME integration COMMAND sis_integration_tests)
        set_tests_properties(integration PROPERTIES LABELS integration)
    endif()
endif()
