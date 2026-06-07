cmake_minimum_required(VERSION 3.25)

# ── db module ──────────────────────────────────────────────────────────────────
add_library(db STATIC
    db/connection_pool.cpp
    db/connection_pool.hpp
)
target_include_directories(db PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(db
    PUBLIC
        libpqxx::pqxx
        spdlog::spdlog
        fmt::fmt
    PRIVATE
        project_warnings
)

# ── auth module ────────────────────────────────────────────────────────────────
add_library(auth STATIC
    auth/jwt_manager.cpp
    auth/jwt_manager.hpp
    auth/middleware.cpp
    auth/middleware.hpp
)
target_include_directories(auth PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(auth
    PUBLIC
        jwt-cpp::jwt-cpp
        OpenSSL::SSL
        OpenSSL::Crypto
        nlohmann_json::nlohmann_json
        spdlog::spdlog
    PRIVATE
        project_warnings
        db
)

# ── chat module ────────────────────────────────────────────────────────────────
add_library(chat STATIC
    chat/session_manager.cpp
    chat/session_manager.hpp
    chat/claude_client.cpp
    chat/claude_client.hpp
    chat/chat_handler.cpp
    chat/chat_handler.hpp
)
target_include_directories(chat PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(chat
    PUBLIC
        nlohmann_json::nlohmann_json
        CURL::libcurl
        spdlog::spdlog
        fmt::fmt
    PRIVATE
        project_warnings
        db
)

# ── calllog module ─────────────────────────────────────────────────────────────
add_library(calllog STATIC
    calllog/call_log_handler.cpp
    calllog/call_log_handler.hpp
    calllog/call_log_repository.cpp
    calllog/call_log_repository.hpp
)
target_include_directories(calllog PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(calllog
    PUBLIC
        nlohmann_json::nlohmann_json
        spdlog::spdlog
    PRIVATE
        project_warnings
        db
)

# ── server module ──────────────────────────────────────────────────────────────
add_library(server STATIC
    server/app.cpp
    server/app.hpp
    server/websocket_handler.cpp
    server/websocket_handler.hpp
)
target_include_directories(server PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(server
    PUBLIC
        Crow::Crow
        nlohmann_json::nlohmann_json
        spdlog::spdlog
    PRIVATE
        project_warnings
        chat
        calllog
        auth
        db
)

# ── main executable ────────────────────────────────────────────────────────────
add_executable(chatbot_server main.cpp)
target_link_libraries(chatbot_server
    PRIVATE
        server
        project_warnings
)

install(TARGETS chatbot_server DESTINATION bin)

