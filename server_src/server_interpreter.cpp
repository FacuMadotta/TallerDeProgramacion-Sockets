#include "server_interpreter.h"

#include <algorithm>

#include "../common_src/constants.h"

#define GREET "Hello, "
#define INITIAL_MONEY "Initial balance: "
#define CURRENT_CAR "Car "
#define CAR_BOUGHT "New cars name: "
#define YEAR ", year: "
#define PRICE ", price: "
#define REMAINING_BALANCE " --- remaining balance: "
#define ERROR "Error: "
#define NO_CAR "No car bought"
#define SPACE " "
#define SENT " sent"
#define CAR " cars"
#define NO_MONEY "Insufficient funds"
#define UNDEFINED_CAR Car("", 0, 0)
#define EOL "\n"

ServerInterpretor::ServerInterpretor(ServerProtocol& protocol, Player& player,
                                     std::vector<Car>& market):
        protocol(protocol), player(player), market(market) {}

Car ServerInterpretor::find_car(const std::string& name_car){
    auto i = std::find_if(market.begin(), market.end(),
        [&](const Car& c) { return c.name_car() == name_car; });
    if (i != market.end()) {
        return Car(i->name_car(), i->year_car(), i->price_car());
    }
    return UNDEFINED_CAR;
}

void ServerInterpretor::handle_error(const std::string& error){
    protocol.send_action_code(SEND_ERROR_MESSAGE);
    protocol.send_error_message(error);
}

void ServerInterpretor::handle_car(const Car& car){
    protocol.send_car(car);
}

void ServerInterpretor::handle_money(const uint32_t& money){
    protocol.send_money(money);
}

std::string ServerInterpretor::handle_initial_moneey(const std::string& name){
    std::ostringstream response;
    response << GREET << name << EOL;
    response << INITIAL_MONEY << player.get_current_money() << EOL;
    protocol.send_action_code(SEND_INITIAL_MONEY);
    handle_money(player.get_current_money());
    return response.str();
}

std::string ServerInterpretor::handle_get_current_car(){
    std::ostringstream response;
    Car current_car = player.get_current_car();
    if (current_car.name_car() == "") {
        response << ERROR << NO_CAR << EOL;
        handle_error(NO_CAR);
    } else {
        response << CURRENT_CAR << current_car.name_car() << SPACE
        << current_car.price_car() << SPACE << current_car.year_car() << SENT
        << EOL;
        protocol.send_action_code(SEND_CURRENT_CAR);
        handle_car(player.get_current_car());
    }
    return response.str();
}

std::string ServerInterpretor::handle_buy_car(const std::string& car_wanted){
    std::ostringstream response;
    Car selected_car = find_car(car_wanted);
    if (player.get_current_money() < selected_car.price_car()) {
        response << ERROR << NO_MONEY << EOL;
        handle_error(NO_MONEY);
    } else {
        player.set_new_car(selected_car);
        player.sub_money(selected_car.price_car());
        Car current_car = player.get_current_car();
        response << CAR_BOUGHT << current_car.name_car() << REMAINING_BALANCE << player.get_current_money() << EOL;
        protocol.send_action_code(SEND_CAR_BOUGHT);
        handle_car(player.get_current_car());
                handle_money(player.get_current_money());
    }
    return response.str();
}

std::string ServerInterpretor::handle_market_info(){
    std::ostringstream response;
    response << market.size() << CAR << SENT << EOL;
    protocol.send_action_code(SEND_MARKET_INFO);
    protocol.send_length(market.size());
    for (const Car& c: market) {
        handle_car(c);
    }
    return response.str();
}

std::string ServerInterpretor::process_response(const uint8_t& code) {
    std::string response;
    std::string msg_data;
    switch (code) {
        case SEND_USERNAME:
            msg_data = protocol.receive_message(); 
            response = handle_initial_moneey(msg_data);
            break;
        case GET_CURRENT_CAR: {
            response = handle_get_current_car();
            break;
        }
        case BUY_CAR: {
            msg_data = protocol.receive_message(); 
            response = handle_buy_car(msg_data);
            break;
        }
        case GET_MARKET_INFO: {
            response = handle_market_info();
            break;
        }
        default:
            break;
    }
    return response;
}
