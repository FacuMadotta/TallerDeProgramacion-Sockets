#ifndef CLIENT_H
#define CLIENT_H
#include <string>

#include "../common_src/socket.h"

#include "client_protocol.h"

class Client {
private:
    ClientProtocol protocol;

public:
    Client(const std::string& host, const std::string& port);
    void run(std::string& line);
};

#endif
