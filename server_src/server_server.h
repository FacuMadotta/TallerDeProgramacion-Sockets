#ifndef SERVER_H
#define SERVER_H
#include <string>
#include <vector>
#include "server_protocol.h"
#include "../common_src/player.h"
#include "../common_src/car.h"

struct GameData
{
    Player player;
    std::vector<Car> market;
};

class Server {
private:
    ServerProtocol protocol;

public:
    explicit Server(const std::string& port);
    void run(const std::string& file);
    GameData read_file(std::ifstream& file);
};

#endif
