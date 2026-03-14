#include "websocket.hpp"
#include "../listener/orderbook_listener.hpp"
#include <iostream>


WebSocketClient::WebSocketClient(const std::string& host, const std::string& port, const std::string& target, const std::string& api_key)
    : host_(host),
      port_(port),
      target_(target),
      api_key_(api_key),
      ssl_ctx_(boost::asio::ssl::context::tlsv12_client),
      resolver_(io_context_),
      ws_(io_context_, ssl_ctx_)
{
    // Use default cert store
    ssl_ctx_.set_default_verify_paths();
    ssl_ctx_.set_verify_mode(boost::asio::ssl::verify_peer);
}

void WebSocketClient::connect_and_listen() {
    try {
        auto const results = resolver_.resolve(host_, port_);
        boost::asio::connect(ws_.next_layer().next_layer(), results.begin(), results.end());

        // TLS handshake
        ws_.next_layer().handshake(boost::asio::ssl::stream_base::client);

        // Optional API key header
        if (!api_key_.empty()) {
            ws_.set_option(boost::beast::websocket::stream_base::decorator(
                [this](boost::beast::websocket::request_type& req) {
                    req.set("Authorization", api_key_);
                }
            ));
        }

        // WebSocket handshake
        ws_.handshake(host_, target_);

        // === Stream interval tracking ===
        auto lastMessageTime = std::chrono::steady_clock::now();

        // Read messages loop
        boost::beast::flat_buffer buffer;
        while (true) {
            ws_.read(buffer);
            std::string msg = boost::beast::buffers_to_string(buffer.data());

            // === Stream interval calculation ===
            auto now = std::chrono::steady_clock::now();
            std::chrono::duration<double, std::milli> interval = now - lastMessageTime;
            lastMessageTime = now;

            lastStreamInterval_.store(interval.count());  // Save to atomic
            // Optional debug print:
            // std::cout << "[WebSocket] Stream interval: " << interval.count() << " ms\n";

            try {
                nlohmann::json parsed = nlohmann::json::parse(msg);
                OrderBookListener::getInstance().setSnapshot(parsed);
            } catch (const std::exception& e) {
                std::cerr << "[WebSocket] JSON parse error: " << e.what() << "\n";
            }

            buffer.consume(buffer.size());
        }

    } catch (const std::exception& e) {
        std::cerr << "WebSocket error: " << e.what() << std::endl;
    }
}


