#pragma once

#include <memory>

#include <boost/asio.hpp>

class Session : public std::enable_shared_from_this<Session>{
public:
	Session(boost::asio::ip::tcp::socket socket): socket_(std::move(socket)) {};

	void Start() {
		do_read();
	}

private:
	void do_read() {
		std::cout << "try_read " << std::endl;
		auto self = shared_from_this();
		socket_.async_read_some(
			boost::asio::buffer(data_, max_length),
			[this, self](boost::system::error_code ec, std::size_t length) {
				std::cout << "do_read " << ec << std::endl;
				if (!ec) {
					do_write(length);
				}
			}
		);
	}

	void do_write(std::size_t length) {
		auto self = shared_from_this();
		boost::asio::async_write(
			socket_,
			boost::asio::buffer(data_, length),
			[this, self](boost::system::error_code ec, std::size_t length) {
				if (!ec) {
					do_read();
				}
			}
		);
	}

	boost::asio::ip::tcp::socket socket_;
	enum {max_length = 1024};
	char data_[max_length];
};


class TcpServer {
public:
	TcpServer(boost::asio::io_context& ioc, short port)
		: acceptor_(ioc, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)) {};

	void do_accept() {
		std::cout << "try_accept " << std::endl;
		acceptor_.async_accept(
			[this](boost::system::error_code ec, boost::asio::ip::tcp::socket socket) {
				std::cout << "do_accept result: " << ec << std::endl;
				if (!ec) {
					std::make_shared<Session>(std::move(socket))->Start();
				}
				do_accept();
			}
		);
	}
private:
	boost::asio::ip::tcp::acceptor acceptor_;
};