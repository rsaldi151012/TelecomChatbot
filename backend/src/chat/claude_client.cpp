#include "chat/claude_client.hpp"

#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>
#include <fmt/format.h>

#include <sstream>
#include <stdexcept>
#include <string>

namespace telecom::chat {

namespace {

constexpr std::string_view k_api_url  = "https://api.anthropic.com/v1/messages";
constexpr std::string_view k_model    = "claude-sonnet-4-20250514";
constexpr int              k_max_tokens = 1024;
constexpr std::string_view k_api_version = "2023-06-01";

struct CurlContext {
    std::string        buffer;
    StreamCallbacks*   callbacks{nullptr};
};

// Called by libcurl for each received chunk
std::size_t write_callback(char* ptr, std::size_t /*size*/,
                           std::size_t nmemb, void* userdata) {
    auto* ctx = static_cast<CurlContext*>(userdata);
    ctx->buffer.append(ptr, nmemb);

    // Process complete SSE lines
    std::size_t pos = 0;
    while (true) {
        auto newline = ctx->buffer.find('\n', pos);
        if (newline == std::string::npos) break;

        std::string_view line{ctx->buffer.data() + pos, newline - pos};
        pos = newline + 1;

        if (!line.starts_with("data: ")) continue;
        auto data = line.substr(6);
        if (data == "[DONE]") {
            if (ctx->callbacks->on_done) ctx->callbacks->on_done();
            break;
        }

        try {
            auto json  = nlohmann::json::parse(data);
            auto type  = json.value("type", "");

            if (type == "content_block_delta") {
                auto delta = json["delta"];
                if (delta.value("type", "") == "text_delta") {
                    auto text = delta["text"].get<std::string>();
                    if (ctx->callbacks->on_token) ctx->callbacks->on_token(text);
                }
            }
        } catch (const nlohmann::json::exception& ex) {
            spdlog::warn("SSE parse error: {}", ex.what());
        }
    }

    // Keep unprocessed remainder
    ctx->buffer = ctx->buffer.substr(pos);
    return nmemb;
}

}  // namespace

struct ClaudeClient::Impl {
    std::string api_key;
};

ClaudeClient::ClaudeClient(std::string api_key)
    : m_impl{std::make_unique<Impl>(std::move(api_key))} {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

ClaudeClient::~ClaudeClient() {
    curl_global_cleanup();
}

void ClaudeClient::stream(
    const std::vector<Message>& history,
    const std::string&          system_prompt,
    StreamCallbacks             callbacks
) {
    // Build request body
    nlohmann::json messages = nlohmann::json::array();
    for (const auto& msg : history) {
        messages.push_back({{"role", msg.role}, {"content", msg.content}});
    }

    nlohmann::json body = {
        {"model",      k_model},
        {"max_tokens", k_max_tokens},
        {"stream",     true},
        {"system",     system_prompt},
        {"messages",   std::move(messages)},
    };

    std::string body_str = body.dump();

    // Set up curl
    CURL* curl = curl_easy_init();
    if (curl == nullptr) {
        throw std::runtime_error{"Failed to initialise libcurl"};
    }

    curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, fmt::format("x-api-key: {}", m_impl->api_key).c_str());
    headers = curl_slist_append(headers, fmt::format("anthropic-version: {}", k_api_version).c_str());

    CurlContext ctx{.callbacks = &callbacks};

    curl_easy_setopt(curl, CURLOPT_URL,            k_api_url.data());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER,     headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS,     body_str.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,  write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA,      &ctx);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT,        120L);

    CURLcode res = curl_easy_perform(curl);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        auto err = fmt::format("curl error: {}", curl_easy_strerror(res));
        if (callbacks.on_error) callbacks.on_error(err);
        throw std::runtime_error{err};
    }
}

}  // namespace telecom::chat

