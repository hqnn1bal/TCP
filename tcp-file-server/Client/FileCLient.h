#pragma once 

#include <boost/asio.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#define max_length 1024

using tcp = boost::asio::ip::tcp;

class Client : public std::enable_shared_from_this<Client> {
private:
	tcp::socket socket;
	tcp::resolver resolver;
	char data[max_length];

	void do_read();
public:
	inline void start() { std::cout << "Connected"; this->do_read(); };
	Client(boost::asio::io_context& io_context, const std::string& host, short port);
	void send_request(const std::string& request);
};