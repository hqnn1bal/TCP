#pragma once
#include <boost/asio.hpp>
#include <memory>
#include <set>
#include "Server.h"
#include <string>

#define max_length 1024

using tcp = boost::asio::ip::tcp;

class FileSession : public std::enable_shared_from_this<FileSession> {
private:
	tcp::socket socket;
	char data[max_length];
	FileServer& fileServer;

	void do_read();
public:
	void start();
	FileSession(tcp::socket socket, FileServer& fileServer);
	void handle_request(std::string& request);
};