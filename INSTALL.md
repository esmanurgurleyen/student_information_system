# Installation Guide

## Requirements

- Windows 10/11 or a Linux desktop
- Docker Engine and Docker Desktop
- Git
- Bash
- Internet access for Docker Hub and package downloads

## Windows Setup

1. Install Docker Desktop:

   ```powershell
   winget install --id Docker.DockerDesktop --exact
   ```

2. Start Docker Desktop and wait until Docker Engine reports that it is running.
3. Enable WSL 2 if Docker Desktop requests it.
4. Verify Docker:

   ```powershell
   docker version
   ```

## Clone the Repository

```bash
git clone https://github.com/esmanurgurleyen/student_information_system.git
cd student_information_system
```

## Configure the Environment

```bash
cp .env.example .env
```

Update at least `DOCKER_USERNAME` in `.env`:

```text
DOCKER_USERNAME=esmanurgurleyen
```

The remaining values may use the defaults provided in `.env.example`.

## Make Scripts Executable

```bash
chmod +x scripts/*.sh
```

## Start the System

```bash
./scripts/start.sh
```

The script creates the Docker network and named volume, starts PostgreSQL,
waits for database readiness with `pg_isready`, builds the application image,
and starts the application container.

Running `start.sh` again is safe and recreates the project containers while
preserving PostgreSQL data in the named volume.

## Verify the Installation

```bash
./scripts/status.sh
docker ps
docker exec sis-postgres pg_isready -U sis_user -d sis_db
```

The database is ready when `pg_isready` reports:

```text
/var/run/postgresql:5432 - accepting connections
```

## Build and Test Without Docker

On Ubuntu, install the C++ dependencies and build the application:

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake pkg-config libpqxx-dev
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The PostgreSQL integration test is opt-in. Configure with
`-DSIS_ENABLE_INTEGRATION_TESTS=ON` and provide the database connection through
the `POSTGRES_*` environment variables.

## Stop the System

```bash
./scripts/stop.sh
```

This removes the project containers and network but preserves the named volume.

## Reset the System

```bash
./scripts/reset.sh
```

This removes containers, the network, and the PostgreSQL volume. Reset deletes
all database data.

## Push the Application Image

Sign in to Docker Hub before pushing:

```bash
docker login
./scripts/push.sh
```
