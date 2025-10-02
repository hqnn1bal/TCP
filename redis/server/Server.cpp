#include "Server.h"
#include "Session.h"

using error_code = boost::system::error_code;

Server::Server(boost::asio::io_context& io, short port) :
	acceptor(io, tcp::endpoint(tcp::v4(), port)) {
	std::cerr << "Server started\n";
	this->do_accept();
}

Server::~Server()
{
	std::cerr << "Server shutting down\n";
}

void Server::do_accept() {
	this->acceptor.async_accept(
		[this](error_code e, tcp::socket socket) {
			std::cerr << "Server accepting...\n";
			if (!e) {
				this->session_count += 1;
				std::make_shared<Session>(std::move(socket), this->dataBase, session_count)->start();
			}
		}
	);
}