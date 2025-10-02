#include "Server.h"

void ChatServer::do_accept()
{
    acceptor.async_accept(
        [this](boost::system::error_code ec, tcp::socket socket) {
            if (!ec) {
                std::make_shared<ChatSession>(std::move(socket), session)->start();
            }
            do_accept();
        });
}

ChatServer::ChatServer(boost::asio::io_context& io_context, short port)
    : acceptor(io_context, tcp::endpoint(tcp::v4(), port)), session() {
    do_accept();
}
