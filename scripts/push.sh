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

DOCKER_USERNAME="${DOCKER_USERNAME:-}"
APP_IMAGE="${APP_IMAGE:-sis-project-app}"
APP_TAG="${APP_TAG:-v1.0}"

if ! docker info >/dev/null 2>&1; then
    echo "[ERROR] Docker daemon is not running or Docker is not installed." >&2
    exit 1
fi

if [[ -z "$DOCKER_USERNAME" ]]; then
    echo "[ERROR] DOCKER_USERNAME must be set in .env." >&2
    exit 1
fi

LOCAL_IMAGE="${APP_IMAGE}:${APP_TAG}"
REMOTE_IMAGE="${DOCKER_USERNAME}/${APP_IMAGE}:${APP_TAG}"

docker build -t "$LOCAL_IMAGE" "$PROJECT_ROOT"
docker tag "$LOCAL_IMAGE" "$REMOTE_IMAGE"
docker tag "$LOCAL_IMAGE" "${DOCKER_USERNAME}/${APP_IMAGE}:latest"
docker push "$REMOTE_IMAGE"
docker push "${DOCKER_USERNAME}/${APP_IMAGE}:latest"

echo "[SUCCESS] Pushed $REMOTE_IMAGE"
