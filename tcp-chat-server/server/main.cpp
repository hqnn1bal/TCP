#include "Server.h"
#include <boost/asio.hpp>

using namespace boost::asio;

int main(int argc, char* argv[]) {
    try {
        if (argc < 2) {
            std::cerr << "Usage: tcp_chat_server <port>\n";
            return 1;
        }
        boost::asio::io_context io_context;
        ChatServer server(io_context, std::atoi(argv[1]));
        io_context.run();
    }
    catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << "\n";
    }
}