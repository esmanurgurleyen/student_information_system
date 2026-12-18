# Student Information System (SIS)

## 📌 Project Overview

The **Student Information System (SIS)** is a software project designed to manage and organize student-related academic information in a centralized system.

The main goal of this project is to provide an organized and efficient environment for managing student records, academic information, and administrative operations.

This project is developed as part of a software development workflow, following structured version control practices and containerization principles.

## 🎯 Project Objectives

- Develop a centralized student information management system.
- Organize and manage student-related academic records.
- Establish a structured and maintainable software development environment.
- Apply Git and GitHub version control practices.
- Use Docker for containerization and environment management.

## 🛠️ Technologies & Tools

- **Git & GitHub:** Version control and project management.
- **Docker:** Containerization and deployment environment.
- **Docker Hub:** Container image management.
- **Bash:** Automation scripts.
- **GitHub Projects:** Task tracking and development planning.
- **C++17, CMake, and libpqxx:** Student CLI and PostgreSQL access.
- **PostgreSQL:** Persistent student record storage.

## 📂 Project Structure

    student-information-system/
    │
    ├── README.md
    ├── LICENSE
    ├── .gitignore
    ├── scripts/
    │   └── ...
    ├── include/
    │   └── ...
    ├── src/
    │   └── ...
    ├── tests/
    │   └── ...
    ├── docs/
    │   └── ...
    └── .github/
        └── workflows/

## 🌿 Branching Strategy

The repository uses a structured Git branching strategy:

- **main:** Contains stable and production-ready code.
- **develop:** Used for ongoing development and integration of new features.

Feature branches should be based on `develop`, reviewed through pull requests,
and merged into `develop` before a planned release to `main`.

To use the repository's commit message template, run:

    git config --local commit.template .github/commit-template.txt

## 🐳 Docker Configuration

Docker provides the application and PostgreSQL containers, a private bridge
network, a persistent named volume, and Bash lifecycle scripts. The Week 2
image is available on
[Docker Hub](https://hub.docker.com/r/esmanurgurleyen/sis-project-app).
Publishing the final Week 3 application image and v1.0 release is tracked in
[issue #23](https://github.com/esmanurgurleyen/student_information_system/issues/23).

## ⚙️ Development Environment

The development environment is prepared to support version control, automation, and container-based workflows.

The initial setup includes:

- Git repository configuration.
- Docker environment preparation.
- Bash script structure.
- Project directory organization.

## 🚀 Getting Started

Clone the repository:

    git clone https://github.com/esmanurgurleyen/student_information_system.git

Navigate to the project directory:

    cd student_information_system

Switch to the integration branch:

    git checkout develop

Copy the environment template and set your Docker Hub username:

    cp .env.example .env

Make the scripts executable:

    chmod +x scripts/*.sh

Start the environment:

    ./scripts/start.sh

Check containers, network, and volume:

    ./scripts/status.sh

Stop and remove the containers and network:

    ./scripts/stop.sh

Remove containers, network, and persistent database volume:

    ./scripts/reset.sh

Push the application image to Docker Hub:

    ./scripts/push.sh

Docker Hub repository:

    https://hub.docker.com/r/esmanurgurleyen/sis-project-app

## Week 2 Architecture

- `postgres:latest`: official PostgreSQL database container
- `sis-project-app:v1.0`: custom C++ application image
- `sis-network`: private bridge network
- `sis-postgres-data`: named volume for PostgreSQL persistence
- No Docker Compose file is used

## Documentation

- [Installation guide](INSTALL.md)
- [User manual](MANUAL.md)
- [Week 1 progress](docs/WEEK1_PROGRESS.md)
- [Week 2 progress](docs/WEEK2_PROGRESS.md)
- [Week 3 progress](docs/WEEK3_PROGRESS.md)
- [Week 3 presentation and demo runbook](docs/WEEK3_PRESENTATION.md)
- [Week 3 PowerPoint slides](docs/WEEK3_PRESENTATION.pptx)

## Bash Scripts

- `scripts/start.sh`: idempotent infrastructure startup
- `scripts/stop.sh`: stop and remove containers and network
- `scripts/reset.sh`: remove containers, network, and database volume
- `scripts/status.sh`: show container, network, and volume state
- `scripts/push.sh`: push versioned and latest Docker Hub images

## 📅 Development Status

**Current Phase:** Complete - application, CI, documentation, presentation, and release

The project has an official PostgreSQL container, a custom C++ application
container, a private Docker network, a persistent named volume, and Bash
orchestration. The C++ CLI, PostgreSQL CRUD, validation, tests, CI workflow,
and presentation materials are complete. The public Docker Hub `v1.0` and
`latest` images are published, and GitHub release
[v1.0.1](https://github.com/esmanurgurleyen/student_information_system/releases/tag/v1.0.1)
includes the Windows Git Bash startup fix.

## Student CLI

Run commands inside the application container:

    docker exec sis-app ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
    docker exec sis-app ./sis list
    docker exec sis-app ./sis update --id 1001 --email ali.yilmaz@school.edu
    docker exec sis-app ./sis delete --id 1001

The CLI validates input, uses parameterized SQL statements, and commits each
database operation in a transaction. See [MANUAL.md](MANUAL.md) for all options.

## Build and Tests

Build and run unit tests locally (Ubuntu):

    sudo apt-get install build-essential cmake pkg-config libpqxx-dev
    cmake -S . -B build
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

PostgreSQL integration tests can be enabled with
`-DSIS_ENABLE_INTEGRATION_TESTS=ON` and require a reachable database using the
`POSTGRES_*` environment variables. GitHub Actions installs PostgreSQL directly
on the Ubuntu runner, then runs the unit and integration tests without pulling
a PostgreSQL service image from Docker Hub.

## 📄 License

This project is licensed under the terms specified in the LICENSE file.

---

**Student Information System (SIS)**

*Organizing academic information through software.*