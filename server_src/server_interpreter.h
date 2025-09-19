#ifndef SERVER_INTERPRETER_H
#define SERVER_INTERPRETER_H

#include <sstream>
#include <vector>

#include "../common_src/car.h"
#include "../common_src/message.h"
#include "../common_src/player.h"

#include "server_protocol.h"

class ServerInterpretor {
    ServerProtocol& protocol;
    Player& player;
    std::vector<Car>& market;
private:
    Car find_car(const std::string& name_car);
    std::string handle_initial_moneey(const std::string& name);
    std::string handle_get_current_car();
    std::string handle_buy_car(const std::string& car_wanted);
    std::string handle_market_info();
    void handle_error(const std::string& error);
    void handle_car(const Car& Car);
    void handle_money(const uint32_t& money);

public:
    ServerInterpretor(ServerProtocol& protocol, Player& player, std::vector<Car>& market);
    std::string process_response(const uint8_t& msg);
};

#endif
