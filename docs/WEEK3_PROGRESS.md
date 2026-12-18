# Week 3 Progress - C++ Application, Testing, and CI

## Completed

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
- [Presentation slides](WEEK3_PRESENTATION.pptx), demo runbook, and presenter Q&A
- PR #18 merged the C++ CRUD and CI implementation into `main`
- PR #27 merged the final documentation and presentation materials
- PR #28 fixed startup from Windows Git Bash

## Validation

- CMake/libpqxx build succeeded in the Docker builder image
- Unit tests passed
- PostgreSQL integration tests passed against an isolated temporary database
- CLI add/list/update/delete commands were verified end to end
- Invalid ID input returned an error
- GitHub Actions passed after PostgreSQL was installed directly on the runner
  to avoid Docker Hub image-pull rate limits
- GitHub Actions passed for PR #27 and PR #28
- Git Bash startup, PostgreSQL readiness, and CLI connectivity were verified
- Docker Hub `v1.0` and `latest` tags were published and verified
- GitHub release [v1.0.1](https://github.com/esmanurgurleyen/student_information_system/releases/tag/v1.0.1)
  was published with the Git Bash startup fix

## Final Deliverables

- [Presentation slides](WEEK3_PRESENTATION.pptx)
- [Demo runbook and presenter Q&A](WEEK3_PRESENTATION.md)
- [Public Docker Hub image](https://hub.docker.com/r/esmanurgurleyen/sis-project-app)
- [GitHub v1.0.1 release](https://github.com/esmanurgurleyen/student_information_system/releases/tag/v1.0.1)
