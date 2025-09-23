#ifndef SERVER_H
#define SERVER_H
#include <string>
#include <vector>

#include "../common_src/car.h"
#include "../common_src/player.h"

#include "server_protocol.h"

struct GameData {
    Player player;
    std::vector<Car> market;
};

class Server {
private:
    ServerProtocol protocol;
    GameData read_file(std::ifstream& file);

public:
    explicit Server(const std::string& port);
    void run(const std::string& file);
};

#endif
