#include "chat/session_manager.hpp"

#include <stdexcept>

namespace telecom::chat {

Session& SessionManager::get_or_create(const std::string& session_id,
                                        const std::string& user_id) {
    std::lock_guard lock{m_mutex};
    auto [it, inserted] = m_sessions.emplace(
        session_id,
        Session{.session_id = session_id, .user_id = user_id}
    );
    return it->second;
}

void SessionManager::append_message(const std::string& session_id, Message msg) {
    std::lock_guard lock{m_mutex};
    auto it = m_sessions.find(session_id);
    if (it == m_sessions.end()) {
        throw std::runtime_error{"Session not found: " + session_id};
    }
    it->second.history.push_back(std::move(msg));
}

void SessionManager::remove(const std::string& session_id) {
    std::lock_guard lock{m_mutex};
    m_sessions.erase(session_id);
}

}  // namespace telecom::chat

