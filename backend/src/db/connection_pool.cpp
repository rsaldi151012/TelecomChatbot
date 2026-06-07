#include "db/connection_pool.hpp"

#include <spdlog/spdlog.h>
#include <stdexcept>

namespace telecom::db {

Pool::Pool(std::string connection_string, std::size_t pool_size)
    : m_connection_string{std::move(connection_string)} {
    for (std::size_t i = 0; i < pool_size; ++i) {
        auto conn = std::make_shared<pqxx::connection>(m_connection_string);
        m_pool.push(std::move(conn));
    }
    spdlog::info("DB pool initialised with {} connections", pool_size);
}

Pool::~Pool() = default;

Pool::Connection::Connection(Pool& pool, std::shared_ptr<pqxx::connection> conn)
    : m_pool{&pool}, m_conn{std::move(conn)} {}

Pool::Connection::~Connection() {
    if (m_pool && m_conn) {
        m_pool->release(std::move(m_conn));
    }
}

Pool::Connection Pool::acquire() {
    std::unique_lock lock{m_mutex};
    m_cv.wait(lock, [this] { return !m_pool.empty(); });
    auto conn = std::move(m_pool.front());
    m_pool.pop();
    return Connection{*this, std::move(conn)};
}

void Pool::release(std::shared_ptr<pqxx::connection> conn) {
    {
        std::lock_guard lock{m_mutex};
        m_pool.push(std::move(conn));
    }
    m_cv.notify_one();
}

}  // namespace telecom::db

