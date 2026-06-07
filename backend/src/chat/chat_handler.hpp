#pragma once

#include "chat/claude_client.hpp"
#include "chat/session_manager.hpp"
#include "db/connection_pool.hpp"

#include <functional>
#include <memory>
#include <string>

namespace telecom::chat {

class Handler {
public:
    Handler(std::shared_ptr<db::Pool> pool, std::string api_key);
    ~Handler();

    Handler(const Handler&)            = delete;
    Handler& operator=(const Handler&) = delete;

    void handle_stream(
        const std::string&          session_id,
        const std::string&          user_id,
        const std::string&          user_message,
        StreamCallback              on_token,
        DoneCallback                on_done,
        ErrorCallback               on_error
    );

private:
    std::shared_ptr<db::Pool> m_pool;
    SessionManager            m_sessions;
    ClaudeClient              m_client;

    static constexpr std::string_view k_system_prompt =
        "You are a helpful customer service agent for a telecom company. "
        "You assist customers with billing inquiries, plan changes, technical support, "
        "and account management. Be concise, professional, and empathetic. "
        "If you cannot resolve an issue, offer to escalate to a human agent.";
};

}  // namespace telecom::chat

