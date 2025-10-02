#include "Session.h"
#include "Utils.h"

using error_code = boost::system::error_code;

void FileSession::do_read()
{
	std::shared_ptr<FileSession> self = this->shared_from_this();
	socket.async_read_some(boost::asio::buffer(data, max_length),
		[this, self](error_code e, std::size_t length) {
			if (!e) {
				std::string request(this->data, length);
				this->handle_request(request);
				this->do_read();
			}
		}
		);
}

void FileSession::start()
{
	this->do_read();
}



FileSession::FileSession(tcp::socket socket, FileServer& fileServer) :
	socket(std::move(socket)), fileServer(fileServer) {}

void FileSession::handle_request(std::string& request)
{
	if (request.rfind("GET", 0) == 0) {
		std::string filename = request.substr(4);
		if (FileUtils::file_exists(filename)) {
			std::vector<char> data = FileUtils::file_read(filename);
			boost::asio::async_write(socket, boost::asio::buffer(data),
				[this, self = this->shared_from_this()](...) {});
		}
		else {
			std::string msg = "ERROR: NO SUCH FILE";
			std::shared_ptr answ = std::make_shared<std::string>(msg);
			boost::asio::async_write(socket, boost::asio::buffer(*answ),
				[this, answ, self = this->shared_from_this()](...) {});
		}
	}
};


