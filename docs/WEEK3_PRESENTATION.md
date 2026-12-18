# Student Information System - Week 3 Presentation

**Topic:** C++ student CRUD, PostgreSQL, testing, and CI

**Suggested duration:** 7-10 minutes, including the live demo

## Slide Outline

### 1. Student Information System

- Week 3: C++ CLI and PostgreSQL CRUD
- System Programming Term Project
- Presenters: add team/member names before presenting

### 2. Goal and Scope

- Manage student records from a command-line application
- Store records persistently in PostgreSQL
- Validate user input and database constraints
- Verify behavior with unit tests, integration tests, and CI

### 3. Architecture

- User invokes the `sis` CLI in the application container
- The CLI calls `StudentRepository`
- `StudentRepository` uses libpqxx to connect to PostgreSQL
- Docker containers communicate over the private `sis-network`
- PostgreSQL data is stored in the `sis-postgres-data` named volume

### 4. CRUD Operations

- **Create:** add a student with ID, name, surname, department, and email
- **Read:** list records ordered by student ID
- **Update:** change one or more fields for an existing ID
- **Delete:** remove a record by ID
- Invalid input, duplicate values, and missing records return errors

### 5. Data Integrity

- Positive integer IDs are required and are the primary key
- Email is unique; required text fields cannot be blank
- SQL values are passed as parameters through libpqxx
- Write operations use transactions and commit only after successful execution
- An uncommitted transaction is rolled back if an operation fails

### 6. Testing and CI

- Unit tests cover input validation
- PostgreSQL integration tests exercise CRUD and database constraints
- GitHub Actions runs CMake, unit/integration tests, and ShellCheck
- CI installs PostgreSQL on the Ubuntu runner rather than pulling a service image
- The post-merge CI run for PR #26 passed

### 7. Docker Operations and Persistence

- `scripts/start.sh` creates the network and volume, starts PostgreSQL, waits
  for `pg_isready`, builds the app image, and starts the app container
- `scripts/status.sh` displays container and storage state
- `scripts/stop.sh` removes containers/network but preserves the volume
- `scripts/reset.sh` removes the volume and permanently deletes its database data

### 8. Live Demo

1. Start the system and confirm PostgreSQL readiness
2. Add a sample student
3. List students and show the new record
4. Update the sample student's email
5. List again and confirm the update
6. Delete the sample student and confirm it is gone

See [Live Demo Runbook](#live-demo-runbook) for exact commands.

### 9. Results and Limitations

- The core CRUD flow and automated checks are complete
- The application is a CLI; it does not include a web UI or authentication
- Use synthetic/demo records during the presentation
- The final Docker Hub image refresh and GitHub v1.0 release are tracked
  separately and are intentionally not part of this presentation task

### 10. Questions

- How does libpqxx help connect C++ to PostgreSQL?
- Why use parameterized SQL and transactions?
- How does the app find PostgreSQL inside Docker?
- What happens to database data after stopping or resetting containers?

## Live Demo Runbook

### Before the Demo

- Use Ubuntu/WSL with Docker available and the repository checked out.
- Ensure Docker Desktop/Engine is running.
- Check that the sample ID and email below are not already in the database.
  If either exists, choose another unused ID/email.
- Use synthetic data only. Do not display `.env` contents or real student data.
- Do not run `scripts/reset.sh` on a database containing data you need.

### Start and Check Readiness

```bash
./scripts/start.sh
./scripts/status.sh
docker exec sis-postgres pg_isready -U sis_user -d sis_db
```

Expected readiness output includes `accepting connections`.

### Add and List

```bash
docker exec sis-app ./sis add \
  --id 9001 \
  --name Demo \
  --surname Student \
  --dept CSE \
  --email demo.student@example.com

docker exec sis-app ./sis list
```

Point out the row with ID `9001`.

### Update and Confirm

```bash
docker exec sis-app ./sis update \
  --id 9001 \
  --email demo.updated@example.com

docker exec sis-app ./sis list
```

Confirm that the email changed while the ID and other fields stayed the same.

### Delete and Confirm

```bash
docker exec sis-app ./sis delete --id 9001
docker exec sis-app ./sis list
```

Confirm that ID `9001` no longer appears.

### Finish Safely

```bash
./scripts/stop.sh
```

`stop.sh` preserves the PostgreSQL volume. Avoid `reset.sh` unless deleting
all stored database data is intended.

## Presenter Q&A

**Why use C++ for this project?**

The project applies C++ classes, types, error handling, and resource management
to a practical database-backed system programming task.

**What does libpqxx do?**

It is the C++ client library used by `StudentRepository` to create PostgreSQL
connections, execute parameterized queries, and manage transactions.

**How do parameterized queries help?**

User-provided values are sent separately from SQL text, which avoids building
queries by concatenating input and helps prevent SQL injection.

**Why use transactions?**

They make each write operation atomic: it commits on success and rolls back if
an exception interrupts the operation.

**How does the app connect to PostgreSQL in Docker?**

Both containers join `sis-network`; the app uses the database container name
`sis-postgres` as its host.

**What persists when containers stop?**

The named volume stores PostgreSQL data. `stop.sh` preserves it; `reset.sh`
deletes it.

**How is PostgreSQL readiness handled?**

`start.sh` polls `pg_isready` and only starts the application after the
database is accepting connections.

**How did CI avoid the earlier Docker Hub rate limit?**

The workflow installs PostgreSQL from Ubuntu packages on the runner instead
of pulling a PostgreSQL service image.

**What is not included?**

The current application is a CLI, not a web system; authentication and a
graphical user interface are outside the current scope.
