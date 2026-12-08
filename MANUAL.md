# Student Information System User Manual

## Container-Based Usage

The application container is part of the Week 2 Docker infrastructure. Week 3
will add the complete interactive and argument-based CRUD commands.

Start the infrastructure:

```bash
./scripts/start.sh
```

Open a shell inside the application container:

```bash
docker exec -it sis-app /bin/bash
./sis
```

Exit the container shell:

```bash
exit
```

## Script Reference

| Command | Purpose |
|---|---|
| `./scripts/start.sh` | Create network and volume, start PostgreSQL, build and start the application |
| `./scripts/stop.sh` | Stop and remove containers and remove the network |
| `./scripts/status.sh` | Display container, network, and volume status |
| `./scripts/reset.sh` | Remove containers, network, and persistent database data |
| `./scripts/push.sh` | Build and push `v1.0` and `latest` application images |

## PostgreSQL Connection

The application connects to PostgreSQL using the container name `sis-postgres`
on port `5432`:

```text
POSTGRES_HOST=sis-postgres
POSTGRES_PORT=5432
POSTGRES_DB=sis_db
POSTGRES_USER=sis_user
```

Check PostgreSQL from Docker:

```bash
docker exec sis-postgres pg_isready -U sis_user -d sis_db
```

## Troubleshooting

### Docker daemon is unavailable

Start Docker Desktop and wait until it reports that the engine is running.
Then rerun the script.

### Port 5432 is already in use

Set another host port in `.env`, for example:

```text
POSTGRES_PORT=5433
```

Restart the system with `start.sh`.

### Containers fail to start

Check logs:

```bash
docker logs sis-postgres
docker logs sis-app
./scripts/status.sh
```

### Reset is required

Use reset only when all database data may be deleted:

```bash
./scripts/reset.sh
./scripts/start.sh
```
