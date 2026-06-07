#include "server/websocket_handler.hpp"

#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>
#include <string>

namespace telecom::server {

void on_ws_open(crow::websocket::connection& conn, chat::Handler& /*handler*/) {
    spdlog::info("WebSocket opened: {}", conn.get_remote_ip());
}

void on_ws_message(crow::websocket::connection& conn,
                   const std::string& data,
                   bool /*is_binary*/,
                   chat::Handler& handler) {
    try {
        auto json       = nlohmann::json::parse(data);
        auto session_id = json.at("session_id").get<std::string>();
        auto user_id    = json.at("user_id").get<std::string>();
        auto message    = json.at("message").get<std::string>();

        handler.handle_stream(
            session_id,
            user_id,
            message,
            // on_token: send each streamed token to the client
            [&conn](std::string_view token) {
                nlohmann::json event = {{"type", "token"}, {"content", token}};
                conn.send_text(event.dump());
            },
            // on_done: signal stream end
            [&conn]() {
                nlohmann::json event = {{"type", "done"}};
                conn.send_text(event.dump());
            },
            // on_error
            [&conn](std::string_view err) {
                nlohmann::json event = {{"type", "error"}, {"message", err}};
                conn.send_text(event.dump());
            }
        );
    } catch (const nlohmann::json::exception& ex) {
        nlohmann::json err = {{"type", "error"}, {"message", ex.what()}};
        conn.send_text(err.dump());
    } catch (const std::exception& ex) {
        spdlog::error("WS handler error: {}", ex.what());
        nlohmann::json err = {{"type", "error"}, {"message", "Internal error"}};
        conn.send_text(err.dump());
    }
}

void on_ws_close(crow::websocket::connection& conn, const std::string& reason) {
    spdlog::info("WebSocket closed {}: {}", conn.get_remote_ip(), reason);
}

}  // namespace telecom::server

