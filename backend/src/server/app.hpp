#pragma once

#include <string>

namespace telecom {

struct ServerConfig {
    std::string db_connection_string;
    std::string anthropic_api_key;
    std::string jwt_secret;
    int         port{8080};
    int         concurrency{4};
};

class App {
public:
    explicit App(ServerConfig config);
    ~App();

    App(const App&)            = delete;
    App& operator=(const App&) = delete;
    App(App&&)                 = default;
    App& operator=(App&&)      = default;

    void run();

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

}  // namespace telecom

