#pragma once

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/asio.hpp>
#include <string>

class WebSocketClient {
public:
    WebSocketClient(const std::string& host, const std::string& port, const std::string& target, const std::string& api_key = "");
    void connect_and_listen();
    double getLastStreamInterval() const {
    return lastStreamInterval_.load();
    }

private:
    std::string host_;
    std::string port_;
    std::string target_;
    std::string api_key_;

    boost::asio::io_context io_context_;
    boost::asio::ssl::context ssl_ctx_;
    boost::asio::ip::tcp::resolver resolver_;
    std::atomic<double> lastStreamInterval_{0.0};  
    boost::beast::websocket::stream<
        boost::beast::ssl_stream<boost::asio::ip::tcp::socket>
    > ws_;
};
