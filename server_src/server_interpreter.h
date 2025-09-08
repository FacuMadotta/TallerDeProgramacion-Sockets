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

public:
    ServerInterpretor(ServerProtocol& protocol, Player& player, std::vector<Car>& market);
    std::ostringstream process_response(const Message& msg);
};

#endif
