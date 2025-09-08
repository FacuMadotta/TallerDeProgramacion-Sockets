#include "client_interpreter.h"

#include <iomanip>
#include <string>

#include "../common_src/constants.h"

#define INITIAL_MONEY "Initial balance: "
#define CURRENT_CAR "Current car: "
#define CAR_BOUGHT "Car bought: "
#define YEAR ", year: "
#define PRICE ", price: "
#define REMAINING_BALANCE "Remaining balance: "
#define ERROR "Error: "
#define EOL "\n"
#define PRECISION_FLOAT 2

std::string ClientInterpreter::float_to_str(float number) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(PRECISION_FLOAT) << number;
    return oss.str();
}

std::string ClientInterpreter::deserialize_car(std::istringstream& oss) {
    std::ostringstream car;
    std::string name;
    float price;
    uint16_t year;
    oss >> name >> year >> price;
    car << name << YEAR << year << PRICE << float_to_str(price);
    return car.str();
}

std::ostringstream ClientInterpreter::process_response(const Message& msg) {
    std::ostringstream response;
    switch (msg.code) {
        case SEND_INITIAL_MONEY:
            response << INITIAL_MONEY << msg.data << EOL;
            break;
        case SEND_CURRENT_CAR: {
            std::istringstream iss(msg.data);
            std::string car = deserialize_car(iss);
            response << CURRENT_CAR << car << EOL;
            break;
        }
        case SEND_CAR_BOUGHT: {
            std::istringstream iss(msg.data);
            uint32_t money;
            std::string car = deserialize_car(iss);
            iss >> money;
            response << CAR_BOUGHT << car << EOL << REMAINING_BALANCE << money << EOL;
            break;
        }
        case SEND_MARKET_INFO: {
            std::istringstream iss(msg.data);
            std::string line;
            while (std::getline(iss, line)) {
                std::istringstream car(line);
                std::string string_car = deserialize_car(car);
                response << string_car << EOL;
            }
            break;
        }
        case SEND_ERROR_MESSAGE: {
            response << ERROR << msg.data << EOL;
            break;
        }
        default:
            break;
    }
    return response;
}
