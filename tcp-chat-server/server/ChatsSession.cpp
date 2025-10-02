#include "ChatSession.h"
#include "ChatSession.h"

void ChatSession::do_read() {
	std::shared_ptr<ChatSession> self = shared_from_this();
	this->socket.async_read_some(boost::asio::buffer(this->data, max_lenght),
		[this, self](error_code e, std::size_t lenght) {
			if (!e) {
				std::string message(data, lenght);
				for (auto& s : sessions) {
					if (s != self) s->deliver(message);
				}
				this->do_read();
			}
			else {
				sessions.erase(self);
			}
		}
	);
}

void ChatSession::start()
{
	sessions.insert(shared_from_this());
	this->do_read();
}

void ChatSession::deliver(const std::string& message)
{
	std::shared_ptr<ChatSession> self = shared_from_this();
	std::shared_ptr<std::string> msg = std::make_shared<std::string>(message);
	boost::asio::async_write(socket, boost::asio::buffer(*msg), [this, self, msg](error_code e, std::size_t) {
		if (e) {
			sessions.erase(self);
		}
		});
}
