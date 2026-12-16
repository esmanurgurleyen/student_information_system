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

*Additional technologies and frameworks will be documented as the project evolves.*

## 📂 Project Structure

    student-information-system/
    │
    ├── README.md
    ├── LICENSE
    ├── .gitignore
    ├── scripts/
    │   └── ...
	│
    ├── src/
    │   └── ...
    │
    ├── docs/
    │   └── ...
    │
    └── ...

## 🌿 Branching Strategy

The repository follows a structured Git branching strategy:

- **main:** Contains stable and production-ready code.
- **develop:** Used for ongoing development and integration of new features.

Feature development and updates will be integrated into the develop branch before being merged into main.

## 🐳 Docker Configuration

Docker will be used to create a consistent development and deployment environment.

Docker Hub will serve as the repository for storing and managing container images.

Further Docker configuration will be added during the development process.

## ⚙️ Development Environment

The development environment is prepared to support version control, automation, and container-based workflows.

The initial setup includes:

- Git repository configuration.
- Docker environment preparation.
- Bash script structure.
- Project directory organization.

## 🚀 Getting Started

Clone the repository:

    git clone <repository-url>

Navigate to the project directory:

    cd student-information-system

Switch to the development branch:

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

## Bash Scripts

- `scripts/start.sh`: idempotent infrastructure startup
- `scripts/stop.sh`: stop and remove containers and network
- `scripts/reset.sh`: remove containers, network, and database volume
- `scripts/status.sh`: show container, network, and volume state
- `scripts/push.sh`: push versioned and latest Docker Hub images

## 📅 Development Status

**Current Phase:** Week 3 - C++ application, testing, and CI

The project has an official PostgreSQL container, a custom C++ application
container, a private Docker network, a persistent named volume, and Bash
orchestration. Week 3 work adds the C++ CLI, PostgreSQL CRUD, validation, and tests.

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
`POSTGRES_*` environment variables. GitHub Actions runs unit and integration
tests against a PostgreSQL service.

## 📄 License

This project is licensed under the terms specified in the LICENSE file.

---

**Student Information System (SIS)**

*Organizing academic information through software.*