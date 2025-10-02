#include "Server.h"
#include "Session.h"

using error_code = boost::system::error_code;

FileServer::FileServer(boost::asio::io_context& io_context, short port) :
	acceptor(io_context, tcp::endpoint(tcp::v4(), port)) {
	std::cerr << "Server starting...\n";
	this->do_accept();
}

void FileServer::do_accept() {
	this->acceptor.async_accept(
		[this](error_code e, tcp::socket socket) {
			std::cerr << "Server accepting...\n";
			if (!e) {
				std::make_shared<FileSession>(std::move(socket), *this)->start();
			}
			this->do_accept();
		}
	);
}