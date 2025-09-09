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

    void send_car(const Car& car);
    void send_money(uint32_t amount);
    void send_error_message(const std::string& msg);
    void send_action_code(uint8_t code);
    Car get_car(std::istringstream& car);
    uint32_t get_money(std::istringstream& car);

public:
    explicit ServerProtocol(const std::string& port);

    bool is_close();
    Message receive_message();
    void send_message(const std::ostringstream& msg, const std::vector<Car>& market);

    ServerProtocol(const ServerProtocol&) = delete;
    ServerProtocol& operator=(const ServerProtocol&) = delete;

    ServerProtocol(ServerProtocol&&) = default;
    ServerProtocol& operator=(ServerProtocol&&) = default;
};

#endif
