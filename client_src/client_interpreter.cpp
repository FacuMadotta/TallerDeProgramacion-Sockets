#include "client_interpreter.h"

#include "../common_src/constants.h"

#define INITIAL_MONEY "Initial balance: "
#define CURRENT_CAR "Current car: "
#define CAR_BOUGHT "Car bought: "
#define REMAINING_BALANCE "Remaining balance: "
#define ERROR "Error: "
#define EOL "\n"

ClientInterpreter::ClientInterpreter(ClientProtocol& protocol): protocol(protocol) {}


std::ostringstream ClientInterpreter::process_response(const uint8_t& code) {
    std::ostringstream response;
    switch (code) {
        case SEND_INITIAL_MONEY:
            response << INITIAL_MONEY << protocol.receive_money() << EOL;
            break;
        case SEND_CURRENT_CAR: {
            Car car = protocol.recv_car();
            response << CURRENT_CAR << car.get_string_car() << EOL;
            break;
        }
        case SEND_CAR_BOUGHT: {
            Car car = protocol.recv_car();
            response << CAR_BOUGHT << car.get_string_car() << EOL << REMAINING_BALANCE
                     << protocol.receive_money() << EOL;
            break;
        }
        case SEND_MARKET_INFO: {
            uint16_t car_count = protocol.receive_length();
            for (int i = 0; i < car_count; i++) {
                Car car = protocol.recv_car();
                response << car.get_string_car() << EOL;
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
