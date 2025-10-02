#include "FileCLient.h"

using namespace boost::asio;

int main(int argc, char** argv) {
	try {
		if (argc < 3) {
			std::cerr << "Usage: tcp_file_client <host> <port>\n";
			return 0;
		}

		io_context io;

		std::shared_ptr<Client> client = std::make_shared<Client>(io, std::string(argv[1]), std::atoi(argv[2]));

		std::thread t([&io]() { io.run(); });

		std::string command;
		while (std::getline(std::cin, command)) {
			if (command == "QUIT") break;
			client->send_request(command);
		}

		io.stop();
		t.join();
	}
	catch (std::exception& e) {
		std::cerr << e.what();
	}
}