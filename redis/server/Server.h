#pragma once 
#include <boost/asio.hpp>
#include <unordered_map>
#include <string>
#include <iostream>

using tcp = boost::asio::ip::tcp;

class Server {
private:
	unsigned int session_count = 0;
	tcp::acceptor acceptor;
	std::unordered_map<std::string, std::string> dataBase;

	void do_accept();
public:
	Server(boost::asio::io_context& io, short port);
	~Server();
};