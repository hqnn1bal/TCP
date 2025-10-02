#include "FileCLient.h"

using error_code = boost::system::error_code;

void Client::do_read()
{
	std::shared_ptr<Client> self = this->shared_from_this();
	this->socket.async_read_some(boost::asio::buffer(data),
		[this, self](error_code e, std::size_t size) {
			if (!e) {
				std::string resp(data, size);
				std::cerr << "Server responce: " << resp << '\n';
				this->do_read();
			}
			else {
				std::cerr << e.what();
			}
		}
		);
}

Client::Client(boost::asio::io_context& io_context, const std::string& host, short port)
	: socket(io_context), resolver(io_context)
{
	std::cerr << "Connecting to " << host << ":" << port << std::endl;
	try {
		boost::asio::connect(this->socket, this->resolver.resolve(host, std::to_string(port)));
	}
	catch (std::exception& e) {
		std::cerr << e.what() << '\n';
	}
	std::cerr << "Connected\n";
}

void Client::send_request(const std::string& request)
{
	std::shared_ptr<Client> self = this->shared_from_this();
	std::string message = request + '\n';
	boost::asio::async_write(socket, boost::asio::buffer(message),
		[this, self](error_code e, std::size_t size) {
			if (e) { std::cerr << "Error sending:" << e.what() << '\n'; }
		}
		);
}


