# Telecom Chatbot

Local telecom customer service chatbot — C++23 backend, React/TypeScript frontend, PostgreSQL, hosted on Docker.

## Prerequisites

- Docker Desktop (or Docker Engine + Compose v2)
- An Anthropic API key

## Quick start

```bash
cp .env.example .env
# Edit .env — fill in POSTGRES_PASSWORD, ANTHROPIC_API_KEY, JWT_SECRET

docker compose up --build
```

Open http://localhost in your browser.

## Services

| Service  | Internal port | Purpose                   |
|----------|---------------|---------------------------|
| nginx    | 80 (host)     | Reverse proxy             |
| backend  | 8080          | C++ REST + WebSocket API  |
| frontend | 3000          | React SPA (Vite)          |
| postgres | 5432          | PostgreSQL 16             |

## Routes

| Method | Path              | Auth     | Purpose              |
|--------|-------------------|----------|----------------------|
| POST   | /api/auth/login   | None     | Get JWT              |
| WS     | /ws/chat          | JWT      | Streaming chat       |
| GET    | /api/calllogs     | JWT      | List call logs       |
| POST   | /api/calllogs     | JWT      | Create call log      |
| PUT    | /api/calllogs/:id | JWT      | Update call log      |
| DELETE | /api/calllogs/:id | JWT/admin| Delete call log      |
| GET    | /api/admin/users  | JWT/admin| List users           |

## Building the backend locally (without Docker)

```bash
cd backend

# Install deps with Conan 2
conan install . --output-folder=build --build=missing -s build_type=Release -s compiler.cppstd=23

# Configure
cmake -B build \
  -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Release \
  -G Ninja

# Build
cmake --build build --parallel
```

## Default credentials

Username: `admin`  Password: `changeme`

**Change the default password immediately in production.**

