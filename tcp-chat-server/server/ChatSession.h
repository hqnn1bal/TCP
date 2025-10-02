#pragma once

#include <boost/asio.hpp>
#include <iostream>
#include <memory>
#include <set>
#include <string>

#define max_lenght 1024

using tcp = boost::asio::ip::tcp;
//using io = boost::asio;
using error_code = boost::system::error_code;

class ChatSession : public std::enable_shared_from_this<ChatSession> {
private:
	tcp::socket socket;
	char data[max_lenght];
	std::set<std::shared_ptr<ChatSession>>& sessions;

	void do_read();
public:
	ChatSession(tcp::socket socket, std::set<std::shared_ptr<ChatSession>>& sessions) :
		socket(std::move(socket)), sessions(sessions) {};

	void start();

	void deliver(const std::string& deliver);
};