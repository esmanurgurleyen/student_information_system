FROM ubuntu:24.04 AS builder

RUN apt-get update && apt-get install -y \
    build-essential cmake libpqxx-dev pkg-config shellcheck \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .
RUN shellcheck scripts/*.sh
ARG SIS_ENABLE_INTEGRATION_TESTS=OFF
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    -DSIS_ENABLE_INTEGRATION_TESTS="${SIS_ENABLE_INTEGRATION_TESTS}" \
    && cmake --build build --parallel \
    && ctest --test-dir build --output-on-failure -R "^unit$"

FROM ubuntu:24.04 AS runtime
RUN apt-get update && apt-get install -y libpqxx-dev postgresql-client \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=builder /app/build/sis ./sis
ENTRYPOINT ["/app/sis"]
