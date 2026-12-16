# Week 3 Progress - C++ Application, Testing, and CI

## Completed Locally

- C++ CLI commands for adding, listing, updating, and deleting students
- PostgreSQL connection using libpqxx
- Parameterized SQL statements and transaction commit/rollback behavior
- Input validation for IDs, text fields, and email addresses
- Console operation and error messages
- Unit tests for input validation
- PostgreSQL integration tests for CRUD, missing records, and duplicate email handling
- GitHub Actions workflow for build, tests, ShellCheck, and Docker image build
- README, installation, and user manual updates

## Validation

- CMake/libpqxx build succeeded in the Docker builder image
- Unit tests passed
- PostgreSQL integration tests passed against an isolated temporary database
- CLI add/list/update/delete commands were verified end to end
- Invalid ID input returned an error

## Remaining Before Release

- Review and stage the changes
- Commit and push manually
- Open and review a Pull Request
- Confirm the GitHub Actions workflow is green
- Push the final Docker image after approval
- Prepare the presentation/demo materials and Blackboard submission
