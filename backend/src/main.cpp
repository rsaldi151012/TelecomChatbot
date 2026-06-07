#include "server/app.hpp"

#include <spdlog/spdlog.h>
#include <cstdlib>
#include <stdexcept>
#include <string>

namespace {

auto env_or_throw(const char* key) -> std::string {
    const char* val = std::getenv(key);  // NOLINT(concurrency-mt-unsafe)
    if (val == nullptr) {
        throw std::runtime_error(std::string{"Missing required env var: "} + key);
    }
    return val;
}

auto env_or_default(const char* key, std::string default_val) -> std::string {
    const char* val = std::getenv(key);  // NOLINT(concurrency-mt-unsafe)
    return (val != nullptr) ? std::string{val} : std::move(default_val);
}

}  // namespace

int main() {
    spdlog::set_level(spdlog::level::info);
    spdlog::info("Starting telecom chatbot backend");

    try {
        telecom::ServerConfig config{
            .db_connection_string = env_or_throw("DATABASE_URL"),
            .anthropic_api_key    = env_or_throw("ANTHROPIC_API_KEY"),
            .jwt_secret           = env_or_throw("JWT_SECRET"),
            .port                 = std::stoi(env_or_default("PORT", "8080")),
            .concurrency          = std::stoi(env_or_default("CONCURRENCY", "4")),
        };

        telecom::App app{std::move(config)};
        app.run();

    } catch (const std::exception& ex) {
        spdlog::critical("Fatal: {}", ex.what());
        return 1;
    }

    return 0;
}

