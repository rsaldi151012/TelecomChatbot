#pragma once

#include <functional>
#include <string>
#include <vector>

namespace telecom::chat {

struct Message {
    std::string role;     // "user" or "assistant"
    std::string content;
};

using StreamCallback = std::function<void(std::string_view token)>;
using DoneCallback   = std::function<void()>;
using ErrorCallback  = std::function<void(std::string_view error)>;

struct StreamCallbacks {
    StreamCallback on_token;
    DoneCallback   on_done;
    ErrorCallback  on_error;
};

class ClaudeClient {
public:
    explicit ClaudeClient(std::string api_key);
    ~ClaudeClient();

    ClaudeClient(const ClaudeClient&)            = delete;
    ClaudeClient& operator=(const ClaudeClient&) = delete;
    ClaudeClient(ClaudeClient&&)                 = default;
    ClaudeClient& operator=(ClaudeClient&&)      = default;

    // Streams response tokens via callbacks (runs synchronously on calling thread)
    void stream(
        const std::vector<Message>& history,
        const std::string&          system_prompt,
        StreamCallbacks             callbacks
    );

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

}  // namespace telecom::chat

