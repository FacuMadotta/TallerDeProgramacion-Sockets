#include "server_protocol.h"

#include <iostream>
#include <sstream>
#include <stdexcept>

#include <arpa/inet.h>

#define ACTION_CODE 1
#define LENGTH 2
#define QUANTITY 4
#define x100 100

ServerProtocol::ServerProtocol(const std::string& port):
        acceptor(port.c_str()), peer(acceptor.accept()) {}

void ServerProtocol::send_car(const Car& car) {
    uint16_t length = htons(car.name_car().size());
    peer.sendall(&length, LENGTH);
    peer.sendall(car.name_car().data(), car.name_car().size());
    uint16_t net_year = htons(car.year_car());
    peer.sendall(&net_year, LENGTH);
    uint32_t to_int = car.price_car() * x100;
    uint32_t net_price = htonl(to_int);
    peer.sendall(&net_price, QUANTITY);
}

void ServerProtocol::send_money(uint32_t amount) {
    uint32_t net_money = htonl(amount);
    peer.sendall(&net_money, QUANTITY);
}

void ServerProtocol::send_error_message(const std::string& msg) {
    Message new_message;
    new_message.data = msg;
    new_message.length = new_message.data.size();
    uint16_t raw_length = htons(new_message.length);
    peer.sendall(&raw_length, LENGTH);
    peer.sendall(new_message.data.data(), new_message.data.size());
}

void ServerProtocol::send_action_code(uint8_t code) { peer.sendall(&code, ACTION_CODE); }

Car ServerProtocol::get_car(std::istringstream& car) {
    std::string name;
    unsigned int tmp_year;
    unsigned int tmp_price;
    car >> name >> tmp_year >> tmp_price;
    uint16_t year = static_cast<uint16_t>(tmp_year);
    float price = static_cast<float>(tmp_price);
    return Car(name, year, price);
}

uint32_t ServerProtocol::get_money(std::istringstream& money) {
    unsigned int tmp_money;
    money >> tmp_money;
    return static_cast<uint32_t>(tmp_money);
}

Message ServerProtocol::receive_message() {
    Message msg{};
    if (!peer.recvall(&msg.code, ACTION_CODE)) {
        return Message{};
    }
    if (msg.code == BUY_CAR || msg.code == SEND_USERNAME) {
        uint16_t raw_length;
        peer.recvall(&raw_length, LENGTH);
        msg.length = ntohs(raw_length);

        msg.data.resize(msg.length, '\0');
        peer.recvall(&msg.data[0], msg.length);
        return msg;
    }
    return msg;
}

void ServerProtocol::send_message(const std::ostringstream& msg, const std::vector<Car>& market) {
    std::istringstream iss(msg.str());
    uint8_t code;
    unsigned int tmp;
    iss >> tmp;
    code = static_cast<uint8_t>(tmp);
    send_action_code(code);
    switch (code) {
        case SEND_INITIAL_MONEY:
            send_money(get_money(iss));
            break;
        case SEND_CURRENT_CAR: {
            send_car(get_car(iss));
            break;
        }
        case SEND_CAR_BOUGHT: {
            send_car(get_car(iss));
            send_money(get_money(iss));
            break;
        }
        case SEND_MARKET_INFO: {
            uint16_t raw_length = htons(market.size());
            peer.sendall(&raw_length, LENGTH);

            for (const Car& c: market) {
                send_car(c);
            }
            break;
        }
        default:
            std::string error;
            iss >> std::ws;
            std::getline(iss, error);
            send_error_message(error);
            break;
    }
}

bool ServerProtocol::is_close() {
    return peer.is_stream_recv_closed() || peer.is_stream_send_closed();
}
