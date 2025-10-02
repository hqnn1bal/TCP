#include "Session.h"

using error_code = boost::system::error_code;

void Session::do_read()
{
	std::shared_ptr<Session> self = this->shared_from_this();
	socket.async_read_some(boost::asio::buffer(data, MAX_LENGTH),
		[this, self](error_code e, std::size_t size) {
			if (!e) {
				std::string command(data, size);
				this->handle_command(command);
			}
			this->do_read();
		}
		);
}

void Session::do_write(const std::string& msg)
{
	std::shared_ptr<Session> self = this->shared_from_this();
	std::shared_ptr<std::string> msg_ptr = std::make_shared<std::string>(msg);
	boost::asio::async_write(this->socket, boost::asio::buffer(*msg_ptr),
		[this, self, msg_ptr](...) {}
		);
}

void Session::handle_command(const std::string& cmd) {
	std::istringstream iss(cmd);
	std::string act, key, val;
	iss >> act >> key;
	if (act == "SET") {
		iss >> val;
		this->dataBase[key] = val;
		this->do_write("OK\n");
	}
	else if(act == "GET") {
		if (this->dataBase.count(key)) {
			this->do_write(this->dataBase[key] + "\n");
		}
		else {
			this->do_write("NO SUCH KEY\n");
		}
	}
	else if (act == "DEL") {
		bool erased = this->dataBase.erase(key);
		this->do_write(erased ? "DELETED\n" : "NO SUCH KEY\n");
	}
	else if (act == "LS") {
		std::string table = "";
		for (std::unordered_map<std::string, std::string>::iterator itr = this->dataBase.begin(); itr != dataBase.end(); itr++) {
			table += "\nKEY: " + (*itr).first + " VAL: " + (*itr).second + '\n';
		}
		this->do_write(table);
	} else {
		this->do_write("INVALID COMMAND\n");
	}
}

Session::Session(tcp::socket socket, std::unordered_map<std::string, std::string>& db, unsigned int id) :
	socket(std::move(socket)), dataBase(db), id(id) {
	std::cerr << "Session " + std::to_string(this->id) + " started\n";
}

Session::~Session()
{
	std::cerr << "Session " + std::to_string(this->id) + " ended\n";
}

void Session::start()
{
	this->do_read();
}
;
