#include <boost/asio.hpp>
#include <iostream>
#include <thread>

using tcp = boost::asio::ip::tcp;

#define max_lenght 1024

void read_loop(tcp::socket& socket) {
    try {
        for (;;) {
            char data[max_lenght];
            boost::system::error_code ec;
            size_t length = socket.read_some(boost::asio::buffer(data), ec);
            if (ec == boost::asio::error::eof) break; 
            if (ec) throw boost::system::system_error(ec);
            std::cout << "[IN] " << std::string(data, length) << std::endl;
        }
    }
    catch (std::exception& e) {
        std::cerr << "Read error: " << e.what() << "\n";
    }
}

int main(int argc, char* argv[]) {
    try {
        if (argc < 3) {
            std::cerr << "Usage: tcp_chat_client <host> <port>\n";
            return 1;
        }

        boost::asio::io_context io_context;
        tcp::resolver resolver(io_context);
        auto endpoints = resolver.resolve(argv[1], argv[2]);
        tcp::socket socket(io_context);
        boost::asio::connect(socket, endpoints);

        std::thread reader(read_loop, std::ref(socket));

        std::string line;
        while (std::getline(std::cin, line)) {
            line += "\n";
            boost::asio::write(socket, boost::asio::buffer(line));
        }

        reader.join();
    }
    catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << "\n";
    }
}
