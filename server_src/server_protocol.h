#ifndef SERVER_PROTOCOL_H
#define SERVER_PROTOCOL_H
#include <string>
#include <vector>

#include "../common_src/car.h"
#include "../common_src/constants.h"
#include "../common_src/message.h"
#include "../common_src/player.h"
#include "../common_src/socket.h"

class ServerProtocol {
private:
    Socket acceptor;
    Socket peer;

public:
    explicit ServerProtocol(const std::string& port);

    bool is_close();
    uint8_t receive_code();
    std::string receive_message();
    void send_car(const Car& car);
    void send_money(const uint32_t& amount);
    void send_error_message(const std::string& msg);
    void send_action_code(const uint8_t& code);
    void send_length(const uint16_t& length);

    ServerProtocol(const ServerProtocol&) = delete;
    ServerProtocol& operator=(const ServerProtocol&) = delete;

    ServerProtocol(ServerProtocol&&) = default;
    ServerProtocol& operator=(ServerProtocol&&) = default;
};

#endif
