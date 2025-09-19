#include "client_client.h"

#include <fstream>
#include <iostream>
#include <sstream>

#include "../common_src/constants.h"

#include "client_interpreter.h"

#define COMMAND_USERNAME "username"
#define COMMAND_GET_MARKET "get_market"
#define COMMAND_GET_CAR "get_current_car"
#define COMMAND_BUY_CAR "buy_car"

Client::Client(const std::string& host, const std::string& port): protocol(host, port) {}

void Client::run(std::string& line) {
    std::istringstream iss(line);
    std::string cmd, arg;
    iss >> cmd >> arg;
    if (cmd == COMMAND_USERNAME) {
        protocol.send_message(SEND_USERNAME, arg);
    } else if (cmd == COMMAND_GET_CAR) {
        protocol.send_message(GET_CURRENT_CAR);
    } else if (cmd == COMMAND_GET_MARKET) {
        protocol.send_message(GET_MARKET_INFO);
    } else if (cmd == COMMAND_BUY_CAR) {
        protocol.send_message(BUY_CAR, arg);
    }
    uint8_t code = protocol.receive_code();
    ClientInterpreter logic(protocol);
    std::ostringstream resp = logic.process_response(code);
    std::cout << resp.str();
}
