# Week 2 Progress - Docker Containers and Bash Orchestration

**Period:** 2 December 2025 - 8 December 2025

## Completed

- Official `postgres:latest` container configuration
- Custom C++ application Dockerfile
- Private Docker network
- Named volume for PostgreSQL persistence
- Database readiness check using `pg_isready`
- Idempotent `start.sh`
- `stop.sh`, `reset.sh`, `status.sh`, and `push.sh`
- `.env.example` environment configuration
- Docker Hub application image tags `v1.0` and `latest`
- `INSTALL.md` and `MANUAL.md`

## Validation

- `start.sh` ran twice successfully
- PostgreSQL reported:

  ```text
  /var/run/postgresql:5432 - accepting connections
  ```

- Container, network, and volume lifecycle tested
- Docker Hub repository:
  https://hub.docker.com/r/esmanurgurleyen/sis-project-app
- No `docker-compose.yml` file exists
