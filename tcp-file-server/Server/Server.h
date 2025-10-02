#pragma once

#include <boost/asio.hpp>
#include <iostream>

using tcp = boost::asio::ip::tcp;

class FileServer {
private:
	tcp::acceptor acceptor;

	void do_accept();
public:
	FileServer(boost::asio::io_context& io_context, short port);
	
};