# Week 3 Progress - C++ Application, Testing, and CI

## Completed Locally

- C++ CLI commands for adding, listing, updating, and deleting students
- PostgreSQL connection using libpqxx
- Parameterized SQL statements and transaction commit/rollback behavior
- Input validation for IDs, text fields, and email addresses
- Console operation and error messages
- Unit tests for input validation
- PostgreSQL integration tests for CRUD, missing records, and duplicate email handling
- GitHub Actions workflow for CMake build, unit and PostgreSQL integration
  tests, and ShellCheck
- README, installation, and user manual updates
- PR #18 merged into `main`

## Validation

- CMake/libpqxx build succeeded in the Docker builder image
- Unit tests passed
- PostgreSQL integration tests passed against an isolated temporary database
- CLI add/list/update/delete commands were verified end to end
- Invalid ID input returned an error
- GitHub Actions passed after PostgreSQL was installed directly on the runner
  to avoid Docker Hub image-pull rate limits

## Remaining Before Release

- Prepare the presentation, demo, and Q&A
- Publish and verify the final Docker image and v1.0 release
- Restore the remote `develop` integration branch
