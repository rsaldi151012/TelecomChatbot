# ── Stage 1: Build ─────────────────────────────────────────────────────────────
FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    ninja-build \
    python3 \
    python3-pip \
    python3-venv \
    git \
    curl \
    ca-certificates \
    libssl-dev \
    pkg-config \
    && rm -rf /var/lib/apt/lists/*

# Install Conan 2 via pip
RUN python3 -m pip install --break-system-packages conan==2.4.1

# Create default Conan profile
RUN conan profile detect --force

WORKDIR /src
COPY conanfile.py .

# Install Conan dependencies (cached layer when conanfile.py unchanged)
RUN conan install . \
    --output-folder=build \
    --build=missing \
    -s build_type=Release \
    -s compiler.cppstd=23

COPY . .

# Configure and build
RUN cmake -B build \
    -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake \
    -DCMAKE_BUILD_TYPE=Release \
    -G Ninja

RUN cmake --build build --parallel

# ── Stage 2: Runtime ────────────────────────────────────────────────────────────
FROM ubuntu:24.04 AS runtime

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    libssl3 \
    libpq5 \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

RUN useradd --system --no-create-home chatbot

WORKDIR /app
COPY --from=builder /src/build/src/chatbot_server .

USER chatbot

EXPOSE 8080

HEALTHCHECK --interval=30s --timeout=5s --start-period=10s \
    CMD curl -f http://localhost:8080/health || exit 1

ENTRYPOINT ["./chatbot_server"]

