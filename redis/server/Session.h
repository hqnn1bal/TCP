#pragma once 
#include <boost/asio.hpp>
#include <memory>
#include <unordered_map>
#include <string>
#include <iostream>

#define MAX_LENGTH 1024

using tcp = boost::asio::ip::tcp;

class Session : public std::enable_shared_from_this<Session> {
private:
	unsigned int id;
	tcp::socket socket;
	std::unordered_map<std::string, std::string>& dataBase;
	char data[MAX_LENGTH];

	void do_read();
	void do_write(const std::string& msg);
	void handle_command(const std::string& cmd);
public:
	Session(tcp::socket socket, std::unordered_map<std::string, std::string>& db, unsigned int id);
	~Session();

	void start();
};