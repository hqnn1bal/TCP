#include"Server.h"
#include<boost/asio.hpp>

int main(int argc, char** argv) {
	try {
		if (argc < 2) {
			std::cerr << "redis-server <port>";
			return 0;
		}
		boost::asio::io_context io;
		Server server(io, std::atoi(argv[1]));

		io.run();
	}
	catch (std::exception& e) {
		std::cerr << e.what();
	}
}