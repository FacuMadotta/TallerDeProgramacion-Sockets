#include "client_interpreter.h"

#include <iomanip>
#include <sstream>

#include "../common_src/constants.h"

#define INITIAL_MONEY "Initial balance: "
#define CURRENT_CAR "Current car: "
#define CAR_BOUGHT "Car bought: "
#define REMAINING_BALANCE "Remaining balance: "
#define ERROR "Error: "
#define EOL "\n"
#define YEAR ", year: "
#define PRICE ", price: "
#define PRECISION_FLOAT 2

ClientInterpreter::ClientInterpreter(ClientProtocol& protocol): protocol(protocol) {}

std::string ClientInterpreter::get_string_car(const Car& car) {
    std::ostringstream car_str;
    car_str << car.name_car() << YEAR << car.year_car() << PRICE << float_to_str(car.price_car());
    return car_str.str();
}

std::string ClientInterpreter::float_to_str(const float& number) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(PRECISION_FLOAT) << number;
    return oss.str();
}

std::ostringstream ClientInterpreter::process_response(const uint8_t& code) {
    std::ostringstream response;
    switch (code) {
        case SEND_INITIAL_MONEY:
            response << INITIAL_MONEY << protocol.receive_money() << EOL;
            break;
        case SEND_CURRENT_CAR: {
            Car car = protocol.recv_car();
            response << CURRENT_CAR << get_string_car(car) << EOL;
            break;
        }
        case SEND_CAR_BOUGHT: {
            Car car = protocol.recv_car();
            response << CAR_BOUGHT << get_string_car(car) << EOL << REMAINING_BALANCE
                     << protocol.receive_money() << EOL;
            break;
        }
        case SEND_MARKET_INFO: {
            uint16_t car_count = protocol.receive_length();
            for (int i = 0; i < car_count; i++) {
                Car car = protocol.recv_car();
                response << get_string_car(car) << EOL;
            }
            break;
        }
        case SEND_ERROR_MESSAGE: {
            std::string str = protocol.recv_string();
            response << ERROR << str << EOL;
            break;
        }
        default:
            break;
    }
    return response;
}
