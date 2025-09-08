#ifndef CLIENT_INTERPRETER_H
#define CLIENT_INTERPRETER_H

#include <sstream>
#include <string>

#include "../common_src/car.h"
#include "../common_src/message.h"

class ClientInterpreter {

public:
    std::ostringstream process_response(const Message& msg);
    std::string deserialize_car(std::istringstream& car);
    std::string float_to_str(float num);
};

#endif
