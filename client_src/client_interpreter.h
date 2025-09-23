#ifndef CLIENT_INTERPRETER_H
#define CLIENT_INTERPRETER_H

#include <sstream>
#include <string>

#include "../common_src/car.h"

#include "client_protocol.h"

class ClientInterpreter {
private:
    ClientProtocol& protocol;
    std::string get_string_car(const Car& car);
    std::string float_to_str(const float& num);

public:
    explicit ClientInterpreter(ClientProtocol& protocol);
    std::ostringstream process_response(const uint8_t& code);
};

#endif
