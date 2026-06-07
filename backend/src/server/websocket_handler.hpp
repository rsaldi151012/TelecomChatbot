#pragma once

#include "chat/chat_handler.hpp"
#include <crow.h>
#include <string>

namespace telecom::server {

void on_ws_open(crow::websocket::connection& conn, chat::Handler& handler);

void on_ws_message(crow::websocket::connection& conn,
                   const std::string& data,
                   bool is_binary,
                   chat::Handler& handler);

void on_ws_close(crow::websocket::connection& conn, const std::string& reason);

}  // namespace telecom::server

