# Student Information System User Manual

## Container-Based Usage

Start the infrastructure:

```bash
./scripts/start.sh
```

Open a shell inside the application container:

```bash
docker exec -it sis-app /bin/bash
```

You can run `./sis --help` from the shell or invoke commands directly with
`docker exec`.

## Student Commands

Add a student:

```bash
docker exec sis-app ./sis add \
  --id 1001 \
  --name Ali \
  --surname Yilmaz \
  --dept CSE \
  --email ali@school.edu
```

List students:

```bash
docker exec sis-app ./sis list
```

Update one or more fields:

```bash
docker exec sis-app ./sis update --id 1001 --email ali.yilmaz@school.edu
docker exec sis-app ./sis update --id 1001 --name Ali --dept ComputerScience
```

Delete a student:

```bash
docker exec sis-app ./sis delete --id 1001
```

IDs must be positive integers. Name, surname, and department are required when
adding a record and cannot be blank. Email must have a valid address shape.
Updates require at least one field. Duplicate IDs/emails and missing records
produce an error message and a non-zero exit status.

## Build and Run Tests

Build and run unit tests on Ubuntu:

```bash
sudo apt-get install build-essential cmake pkg-config libpqxx-dev
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

To include PostgreSQL integration tests, configure with
`-DSIS_ENABLE_INTEGRATION_TESTS=ON` and set `POSTGRES_HOST`, `POSTGRES_PORT`,
`POSTGRES_DB`, `POSTGRES_USER`, and `POSTGRES_PASSWORD`.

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
