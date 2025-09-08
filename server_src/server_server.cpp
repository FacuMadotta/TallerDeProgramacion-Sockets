#include "server_server.h"

#include <fstream>
#include <iostream>
#include <sstream>

#include "server_interpreter.h"

#define COMMAND_MONEY "money"
#define COMMAND_NEW_CAR "car"

Server::Server(const std::string& port): protocol(port) {}

GameData Server::read_file(std::ifstream& file) {
    std::vector<Car> market;
    if (!file.is_open()) {
        return GameData{Player(0), market};
    }
    std::string line;
    uint32_t money = 0;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        if (cmd == COMMAND_MONEY) {
            uint32_t arg;
            iss >> arg;
            money = arg;
        } else if (cmd == COMMAND_NEW_CAR) {
            std::string name;
            uint16_t year;
            float price;
            iss >> name >> year >> price;
            Car car = Car(name, year, price);
            market.push_back(car);
        } else {
            break;
        }

        if (std::cin.eof()) {
            break;
        }
    }
    file.close();
    return GameData{Player(money), market};
}

void Server::run(const std::string& file) {
    std::ifstream data(file);
    GameData game_data = read_file(data);
    ServerInterpretor logic(protocol, game_data.player, game_data.market);
    while (!protocol.is_close()) {
        Message msg = protocol.receive_message();
        if (msg.length == 0) {
            break;
        }
        std::ostringstream response = logic.process_response(msg);
        std::cout << response.str();
    }
}
