#!/bin/bash

# Student Information System - Start Script

set -e

CONTAINER_NAME="sis-container"
IMAGE_NAME="student-information-system"

echo "===================================="
echo " Starting Student Information System"
echo "===================================="

# Build Docker image
echo "[INFO] Building Docker image..."

docker build -t "$IMAGE_NAME" .

# Check if container already exists
if [ "$(docker ps -aq -f name=^${CONTAINER_NAME}$)" ]; then
    echo "[INFO] Removing existing container..."
    docker rm -f "$CONTAINER_NAME"
fi

# Start container
echo "[INFO] Starting container..."

docker run -dit \
    --name "$CONTAINER_NAME" \
    "$IMAGE_NAME"

echo "[SUCCESS] Student Information System is running!"