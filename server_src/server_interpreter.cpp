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

std::ostringstream ServerInterpretor::process_response(const Message& msg) {
    std::ostringstream response;
    std::ostringstream message_to_client;
    switch (msg.code) {
        case SEND_USERNAME:
            response << GREET << msg.data << EOL;
            response << INITIAL_MONEY << player.get_current_money() << EOL;
            message_to_client << SEND_INITIAL_MONEY << SPACE << player.get_current_money();
            break;
        case GET_CURRENT_CAR: {
            Car current_car = player.get_current_car();
            if (current_car.name_car() == "") {
                response << ERROR << NO_CAR << EOL;
                message_to_client << SEND_ERROR_MESSAGE << SPACE << NO_CAR;
            } else {
                response << CURRENT_CAR << current_car.name_car() << SPACE
                         << current_car.price_car() << SPACE << current_car.year_car() << SENT
                         << EOL;
                message_to_client << SEND_CURRENT_CAR << SPACE << current_car.name_car() << SPACE
                                  << current_car.year_car() << SPACE << current_car.price_car();
            }
            break;
        }
        case BUY_CAR: {
            Car selected_car = UNDEFINED_CAR;
            auto i = std::find_if(market.begin(), market.end(),
                                  [&](const Car& c) { return c.name_car() == msg.data; });
            if (i != market.end()) {
                selected_car = Car(i->name_car(), i->year_car(), i->price_car());
            }
            if (player.get_current_money() < selected_car.price_car()) {
                response << ERROR << NO_MONEY << EOL;
                message_to_client << SEND_ERROR_MESSAGE << SPACE << NO_MONEY;
            } else {
                player.set_new_car(selected_car);
                player.sub_money(selected_car.price_car());
                Car current_car = player.get_current_car();
                response << CAR_BOUGHT << current_car.name_car() << REMAINING_BALANCE
                         << player.get_current_money() << EOL;
                message_to_client << SEND_CAR_BOUGHT << SPACE << current_car.name_car() << SPACE
                                  << current_car.year_car() << SPACE << current_car.price_car()
                                  << SPACE << player.get_current_money();
            }
            break;
        }
        case GET_MARKET_INFO: {
            response << market.size() << CAR << SENT << EOL;
            message_to_client << SEND_MARKET_INFO;
            break;
        }
        default:
            break;
    }
    protocol.send_message(message_to_client.str(), market);
    return response;
}
