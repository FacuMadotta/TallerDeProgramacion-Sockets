#include <iostream>

#include "server_server.h"

#define MIN_ARGUMENTS 3
#define PORT argv[1]
#define FILE argv[2]
#define ERROR 1
#define SUCCESS 0
#define WELCOME "Server started"

int main(int argc, const char* argv[]) {
    if (argc != MIN_ARGUMENTS) {
        std::cout << "Use ./server <port> <name_file>" << std::endl;
        return ERROR;
    }
    try {
        Server server(PORT);
        std::cout << WELCOME << std::endl;
        server.run(FILE);
        return SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "Error " << e.what() << std::endl;
        return ERROR;
    }
    return ERROR;
}
