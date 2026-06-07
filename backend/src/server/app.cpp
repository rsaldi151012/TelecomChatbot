#include "server/app.hpp"
#include "server/websocket_handler.hpp"
#include "auth/middleware.hpp"
#include "chat/chat_handler.hpp"
#include "calllog/call_log_handler.hpp"
#include "db/connection_pool.hpp"

#include <crow.h>
#include <spdlog/spdlog.h>
#include <memory>

namespace telecom {

struct App::Impl {
    ServerConfig                    config;
    std::shared_ptr<db::Pool>       db_pool;
    std::unique_ptr<chat::Handler>  chat_handler;
    std::unique_ptr<calllog::Handler> calllog_handler;
    crow::App<crow::CORSHandler>    crow_app;
};

App::App(ServerConfig cfg) : m_impl{std::make_unique<Impl>()} {
    m_impl->config   = std::move(cfg);
    m_impl->db_pool  = std::make_shared<db::Pool>(m_impl->config.db_connection_string, 8);

    m_impl->chat_handler     = std::make_unique<chat::Handler>(
        m_impl->db_pool,
        m_impl->config.anthropic_api_key
    );
    m_impl->calllog_handler  = std::make_unique<calllog::Handler>(m_impl->db_pool);
}

App::~App() = default;

void App::run() {
    auto& app = m_impl->crow_app;

    // CORS
    auto& cors = app.get_middleware<crow::CORSHandler>();
    cors.global()
        .origin("*")
        .methods("GET"_method, "POST"_method, "PUT"_method, "DELETE"_method, "OPTIONS"_method)
        .headers("Content-Type", "Authorization");

    // ── Health ─────────────────────────────────────────────────────────────────
    CROW_ROUTE(app, "/health")([]() {
        return crow::response{200, R"({"status":"ok"})"};
    });

    // ── Auth ───────────────────────────────────────────────────────────────────
    CROW_ROUTE(app, "/api/auth/login").methods("POST"_method)(
        [this](const crow::request& req) {
            return auth::handle_login(req, m_impl->config.jwt_secret, m_impl->db_pool);
        }
    );

    // ── Chat (WebSocket) ───────────────────────────────────────────────────────
    CROW_WEBSOCKET_ROUTE(app, "/ws/chat")
        .onopen([this](crow::websocket::connection& conn) {
            server::on_ws_open(conn, *m_impl->chat_handler);
        })
        .onmessage([this](crow::websocket::connection& conn,
                          const std::string& data, bool is_binary) {
            server::on_ws_message(conn, data, is_binary, *m_impl->chat_handler);
        })
        .onclose([](crow::websocket::connection& conn, const std::string& reason) {
            server::on_ws_close(conn, reason);
        });

    // ── Call Logs (REST) ───────────────────────────────────────────────────────
    CROW_ROUTE(app, "/api/calllogs").methods("GET"_method)(
        [this](const crow::request& req) {
            return m_impl->calllog_handler->get_all(req);
        }
    );
    CROW_ROUTE(app, "/api/calllogs/<int>").methods("GET"_method)(
        [this](const crow::request& req, int id) {
            return m_impl->calllog_handler->get_by_id(req, id);
        }
    );
    CROW_ROUTE(app, "/api/calllogs").methods("POST"_method)(
        [this](const crow::request& req) {
            return m_impl->calllog_handler->create(req);
        }
    );
    CROW_ROUTE(app, "/api/calllogs/<int>").methods("PUT"_method)(
        [this](const crow::request& req, int id) {
            return m_impl->calllog_handler->update(req, id);
        }
    );
    CROW_ROUTE(app, "/api/calllogs/<int>").methods("DELETE"_method)(
        [this](const crow::request& req, int id) {
            return m_impl->calllog_handler->remove(req, id);
        }
    );

    // ── Admin (REST) ───────────────────────────────────────────────────────────
    CROW_ROUTE(app, "/api/admin/users").methods("GET"_method)(
        [this](const crow::request& req) {
            return auth::admin_get_users(req, m_impl->config.jwt_secret, m_impl->db_pool);
        }
    );

    spdlog::info("Listening on port {}", m_impl->config.port);
    app.port(m_impl->config.port)
       .concurrency(m_impl->config.concurrency)
       .run();
}

}  // namespace telecom

