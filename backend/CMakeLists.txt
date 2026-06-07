cmake_minimum_required(VERSION 3.25)

project(
    TelecomChatbot
    VERSION 0.1.0
    DESCRIPTION "Local telecom customer service chatbot backend"
    LANGUAGES CXX
)

# ── Standards & compiler settings ─────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ── Conan-generated package discovery ─────────────────────────────────────────
find_package(Crow REQUIRED)
find_package(libpqxx REQUIRED)
find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(jwt-cpp REQUIRED)
find_package(spdlog REQUIRED)
find_package(fmt REQUIRED)
find_package(OpenSSL REQUIRED)

# ── Compiler warnings ──────────────────────────────────────────────────────────
add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang>:
        -Wall -Wextra -Wpedantic
        -Wshadow -Wconversion -Wsign-conversion
        -Wnull-dereference -Wdouble-promotion
    >
    $<$<CXX_COMPILER_ID:MSVC>:
        /W4 /WX /permissive-
    >
)

# ── Source subdirectory ────────────────────────────────────────────────────────
add_subdirectory(src)

