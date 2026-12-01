# Base image
FROM ubuntu:24.04

# Set working directory
WORKDIR /app

# Install basic development tools
RUN apt-get update && apt-get install -y \
    bash \
    git \
    curl \
    nano \
    && rm -rf /var/lib/apt/lists/*

# Copy project files
COPY . .

# Default command
CMD ["/bin/bash"]