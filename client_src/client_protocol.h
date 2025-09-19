#ifndef CLIENT_PROTOCOL_H
#define CLIENT_PROTOCOL_H
#include <string>
#include <vector>

#include "../common_src/car.h"
#include "../common_src/constants.h"
#include "../common_src/message.h"
#include "../common_src/socket.h"

class ClientProtocol {
private:
    Socket socket;

public:
    ClientProtocol(const std::string& hostname, const std::string& servname);

    void send_message(const uint8_t& code, const std::string& msg);
    void send_message(const uint8_t& code);
    uint8_t receive_code();
    std::string recv_string();
    Car recv_car();
    std::string receive_money();
    uint16_t receive_length();

    ClientProtocol(const ClientProtocol&) = delete;
    ClientProtocol& operator=(const ClientProtocol&) = delete;

    ClientProtocol(ClientProtocol&&) = default;
    ClientProtocol& operator=(ClientProtocol&&) = default;
};

#endif
