#pragma once

#include <pqxx/pqxx>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <queue>
#include <string>

namespace telecom::db {

class Pool {
public:
    Pool(std::string connection_string, std::size_t pool_size);
    ~Pool();

    Pool(const Pool&)            = delete;
    Pool& operator=(const Pool&) = delete;
    Pool(Pool&&)                 = delete;
    Pool& operator=(Pool&&)      = delete;

    // RAII guard — returns connection to pool on destruction
    class Connection {
    public:
        explicit Connection(Pool& pool, std::shared_ptr<pqxx::connection> conn);
        ~Connection();

        Connection(const Connection&)            = delete;
        Connection& operator=(const Connection&) = delete;
        Connection(Connection&&)                 = default;
        Connection& operator=(Connection&&)      = delete;

        [[nodiscard]] pqxx::connection& get() noexcept { return *m_conn; }
        pqxx::connection* operator->() noexcept { return m_conn.get(); }

    private:
        Pool*                                m_pool;
        std::shared_ptr<pqxx::connection>    m_conn;
    };

    [[nodiscard]] Connection acquire();

private:
    void release(std::shared_ptr<pqxx::connection> conn);

    std::string                                   m_connection_string;
    std::queue<std::shared_ptr<pqxx::connection>> m_pool;
    std::mutex                                    m_mutex;
    std::condition_variable                       m_cv;
};

}  // namespace telecom::db

