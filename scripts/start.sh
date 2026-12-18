#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

ENV_FILE="$PROJECT_ROOT/.env"
if [[ ! -f "$ENV_FILE" ]]; then
    ENV_FILE="$PROJECT_ROOT/.env.example"
fi

set -a
# shellcheck disable=SC1090
source "$ENV_FILE"
set +a

NETWORK_NAME="${DOCKER_NETWORK:-sis-network}"
VOLUME_NAME="${DOCKER_VOLUME:-sis-postgres-data}"
DB_CONTAINER="${DB_CONTAINER:-sis-postgres}"
APP_CONTAINER="${APP_CONTAINER:-sis-app}"
APP_IMAGE="${APP_IMAGE:-sis-project-app}"
APP_TAG="${APP_TAG:-v1.0}"
POSTGRES_DB="${POSTGRES_DB:-sis_db}"
POSTGRES_USER="${POSTGRES_USER:-sis_user}"
POSTGRES_PASSWORD="${POSTGRES_PASSWORD:-sis_password}"
POSTGRES_PORT="${POSTGRES_PORT:-5432}"

cleanup_on_error() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        echo "[ERROR] Start failed. Check the messages above." >&2
        docker rm -f "$APP_CONTAINER" "$DB_CONTAINER" >/dev/null 2>&1 || true
        docker network rm "$NETWORK_NAME" >/dev/null 2>&1 || true
    fi
    exit "$exit_code"
}
trap cleanup_on_error EXIT

if ! docker info >/dev/null 2>&1; then
    echo "[ERROR] Docker daemon is not running or Docker is not installed." >&2
    exit 1
fi

docker network inspect "$NETWORK_NAME" >/dev/null 2>&1 ||
    docker network create "$NETWORK_NAME"

docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1 ||
    docker volume create "$VOLUME_NAME"

docker rm -f "$DB_CONTAINER" "$APP_CONTAINER" >/dev/null 2>&1 || true

echo "[INFO] Starting PostgreSQL..."
docker run -d \
    --name "$DB_CONTAINER" \
    --network "$NETWORK_NAME" \
    --restart unless-stopped \
    -e "POSTGRES_DB=$POSTGRES_DB" \
    -e "POSTGRES_USER=$POSTGRES_USER" \
    -e "POSTGRES_PASSWORD=$POSTGRES_PASSWORD" \
    -p "${POSTGRES_PORT}:5432" \
    -v "$VOLUME_NAME:/var/lib/postgresql" \
    postgres:latest

echo "[INFO] Waiting for PostgreSQL..."
for _ in {1..30}; do
    if docker exec "$DB_CONTAINER" pg_isready \
        -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        echo "[SUCCESS] PostgreSQL is ready."
        break
    fi
    sleep 2
done

if ! docker exec "$DB_CONTAINER" pg_isready \
    -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
    echo "[ERROR] PostgreSQL did not become ready in time." >&2
    exit 1
fi

echo "[INFO] Building application image..."
docker build -t "${APP_IMAGE}:${APP_TAG}" "$PROJECT_ROOT"
docker tag "${APP_IMAGE}:${APP_TAG}" "${APP_IMAGE}:latest"

echo "[INFO] Starting application container..."
MSYS_NO_PATHCONV=1 docker run -dit \
    --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    --restart unless-stopped \
    -e "POSTGRES_HOST=$DB_CONTAINER" \
    -e "POSTGRES_PORT=5432" \
    -e "POSTGRES_DB=$POSTGRES_DB" \
    -e "POSTGRES_USER=$POSTGRES_USER" \
    -e "POSTGRES_PASSWORD=$POSTGRES_PASSWORD" \
    --entrypoint /bin/bash \
    "${APP_IMAGE}:${APP_TAG}" \
    -c "tail -f /dev/null"

echo "[SUCCESS] Containers are running."