#ifndef CLIENT_INTERPRETER_H
#define CLIENT_INTERPRETER_H

#include <sstream>
#include <string>

#include "../common_src/car.h"
#include "../common_src/message.h"
#include "client_protocol.h"

class ClientInterpreter {
private:
    ClientProtocol& protocol;
public:
    ClientInterpreter(ClientProtocol& protocol);
    std::ostringstream process_response(const uint8_t& code);
    std::string deserialize_car(Car& car);
    std::string float_to_str(const float& num);
};

#endif
