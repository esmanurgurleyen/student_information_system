#!/bin/bash

# Student Information System - Stop Script

set -e

CONTAINER_NAME="sis-container"

echo "===================================="
echo " Stopping Student Information System"
echo "===================================="

# Check if container exists
if [ "$(docker ps -aq -f name=^${CONTAINER_NAME}$)" ]; then

    echo "[INFO] Stopping container..."
    docker stop "$CONTAINER_NAME" || true

    echo "[INFO] Removing container..."
    docker rm "$CONTAINER_NAME"

    echo "[SUCCESS] Container stopped and removed!"

else
    echo "[WARNING] No running or existing container found."
fi