#pragma once
#include <iostream>
#include <boost/asio.hpp>
#include <memory>
#include <set>
#include <string>
#include "ChatSession.h"

using tcp = boost::asio::ip::tcp;
//using io = boost::asio;

class ChatServer {
private:
	tcp::acceptor acceptor;
	std::set<std::shared_ptr<ChatSession>> session;
	
	void do_accept();
public:
	ChatServer(boost::asio::io_context& io_context, short port);
};