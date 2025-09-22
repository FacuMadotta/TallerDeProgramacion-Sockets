#include <fstream>
#include <iostream>

#include "client_client.h"
#include "client_protocol.h"

#define MIN_ARGUMENTS 4
#define HOSTNAME argv[1]
#define SRV argv[2]
#define FILE argv[3]
#define ERROR 1
#define SUCCESS 0

int main(int argc, char* argv[]) {
    if (argc != MIN_ARGUMENTS) {
        std::cerr << "Use ./client <hostname> <server> <file_name>" << std::endl;
        return ERROR;
    }
    try {
        Client client(HOSTNAME, SRV);
        std::ifstream file(FILE);
        if (!file.is_open()) {
            return ERROR;
        }
        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                client.run(line);
            }
            if (std::cin.eof()) {
                break;
            }
        }
        file.close();
        return SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "Error " << e.what() << std::endl;
        return ERROR;
    }
    return ERROR;
}
