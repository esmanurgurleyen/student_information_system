#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

ENV_FILE="$PROJECT_ROOT/.env"
if [[ ! -f "$ENV_FILE" ]]; then
    ENV_FILE="$PROJECT_ROOT/.env.example"
fi

# shellcheck disable=SC1090
set -a
source "$ENV_FILE"
set +a

NETWORK_NAME="${DOCKER_NETWORK:-sis-network}"
DB_CONTAINER="${DB_CONTAINER:-sis-postgres}"
APP_CONTAINER="${APP_CONTAINER:-sis-app}"

if ! docker info >/dev/null 2>&1; then
    echo "[ERROR] Docker daemon is not running or Docker is not installed." >&2
    exit 1
fi

echo "[INFO] Stopping containers..."
docker rm -f "$APP_CONTAINER" "$DB_CONTAINER" >/dev/null 2>&1 || true

if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network rm "$NETWORK_NAME" >/dev/null
    echo "[SUCCESS] Network removed."
else
    echo "[INFO] Network does not exist."
fi

echo "[SUCCESS] Containers stopped and removed."