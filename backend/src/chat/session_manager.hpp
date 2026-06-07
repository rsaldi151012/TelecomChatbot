#pragma once

#include "chat/claude_client.hpp"

#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace telecom::chat {

struct Session {
    std::string          session_id;
    std::string          user_id;
    std::vector<Message> history;
};

class SessionManager {
public:
    SessionManager() = default;

    [[nodiscard]] Session& get_or_create(const std::string& session_id,
                                         const std::string& user_id);
    void append_message(const std::string& session_id, Message msg);
    void remove(const std::string& session_id);

private:
    std::unordered_map<std::string, Session> m_sessions;
    std::mutex                               m_mutex;
};

}  // namespace telecom::chat

