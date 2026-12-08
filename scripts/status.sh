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
VOLUME_NAME="${DOCKER_VOLUME:-sis-postgres-data}"
DB_CONTAINER="${DB_CONTAINER:-sis-postgres}"
APP_CONTAINER="${APP_CONTAINER:-sis-app}"

if ! docker info >/dev/null 2>&1; then
    echo "[ERROR] Docker daemon is not running or Docker is not installed." >&2
    exit 1
fi

echo "Containers:"
for container in "$DB_CONTAINER" "$APP_CONTAINER"; do
    docker ps -a --filter "name=^/${container}$" \
        --format "table {{.Names}}\t{{.Status}}\t{{.Ports}}" |
        sed "/^NAMES/d"
done

echo ""
echo "Network:"
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    echo "  $NETWORK_NAME: exists"
else
    echo "  $NETWORK_NAME: missing"
fi

echo ""
echo "Volume:"
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    echo "  $VOLUME_NAME: exists"
else
    echo "  $VOLUME_NAME: missing"
fi
