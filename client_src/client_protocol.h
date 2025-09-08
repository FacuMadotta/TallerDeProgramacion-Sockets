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
    std::string recv_string();
    Car recv_car();
    std::string float_to_str(float number);
    std::string serialize_car(const std::string& name, const uint16_t& year,
                              const std::string& price, const uint32_t& money);

public:
    ClientProtocol(const std::string& hostname, const std::string& servname);

    void send_message(const uint8_t& code, const std::string& msg);
    void send_message(const uint8_t& code);
    Message receive_message();

    ClientProtocol(const ClientProtocol&) = delete;
    ClientProtocol& operator=(const ClientProtocol&) = delete;

    ClientProtocol(ClientProtocol&&) = default;
    ClientProtocol& operator=(ClientProtocol&&) = default;
};

#endif
