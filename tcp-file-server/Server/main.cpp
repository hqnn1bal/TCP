#include "Server.h"
#include <boost/asio.hpp>

int main(int argc, char** argv) {
	try {
		if (argc < 2) {
			std::cerr << "Usage: tcp_file_server <port>\n";
			return 1;
		}
		boost::asio::io_context io_context;
		FileServer fserver(io_context, std::atoi(argv[1]));
		io_context.run();
	}
	catch (std::exception& e) {
		std::cerr << e.what();
	}
}