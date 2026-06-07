#include "chat/chat_handler.hpp"

#include <spdlog/spdlog.h>

namespace telecom::chat {

Handler::Handler(std::shared_ptr<db::Pool> pool, std::string api_key)
    : m_pool{std::move(pool)}, m_client{std::move(api_key)} {}

Handler::~Handler() = default;

void Handler::handle_stream(
    const std::string& session_id,
    const std::string& user_id,
    const std::string& user_message,
    StreamCallback     on_token,
    DoneCallback       on_done,
    ErrorCallback      on_error
) {
    auto& session = m_sessions.get_or_create(session_id, user_id);
    session.history.push_back({.role = "user", .content = user_message});

    std::string assistant_reply;

    m_client.stream(
        session.history,
        std::string{k_system_prompt},
        {
            .on_token = [&](std::string_view token) {
                assistant_reply.append(token);
                if (on_token) on_token(token);
            },
            .on_done = [&]() {
                // Persist assistant turn to session history
                session.history.push_back({.role = "assistant", .content = assistant_reply});
                spdlog::debug("Session {} — {} turns", session_id, session.history.size());
                if (on_done) on_done();
            },
            .on_error = [&](std::string_view err) {
                spdlog::error("Claude error in session {}: {}", session_id, err);
                if (on_error) on_error(err);
            },
        }
    );
}

}  // namespace telecom::chat

