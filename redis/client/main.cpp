#include<boost/asio.hpp>
#include<iostream>
#include<exception>

#define MAX_LENGTH 1024;
 
using tcp = boost::asio::ip::tcp;

int main(int argc, char** argv) {
	try {
		if (argc < 3) {
			std::cerr << "redis-client <host> <port>";
			return 0;
		}
		boost::asio::io_context io;
		tcp::resolver resolver(io);
		auto endpoints = resolver.resolve(std::string(argv[1]), std::string(argv[2]));
		tcp::socket socket(io);
		boost::asio::connect(socket, endpoints);

		std::cerr << "Connected to server" + std::string(argv[1]) + " " + std::string(argv[2]) + '\n';
		std::cerr << "Commands: GET key | SET key val | DEL key | LS |QUIT\n";

		for (std::string line; std::getline(std::cin, line);) {
			if (line == "QUIT") return 0;
			else {
				boost::asio::write(socket, boost::asio::buffer(line + '\n'));

				char reply[1024];

				std::size_t size = socket.read_some(boost::asio::buffer(reply, 1024));

				std::cerr << "Server reply: " << std::string(reply, size) << '\n';
			}
		}
	}
	catch (const std::exception& e) {
		std::cerr << e.what();
	}
}
