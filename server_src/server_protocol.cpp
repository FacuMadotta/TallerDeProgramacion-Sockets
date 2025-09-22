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
    send_length(car.name_car().size());
    peer.sendall(car.name_car().data(), car.name_car().size());
    uint16_t net_year = htons(car.year_car());
    peer.sendall(&net_year, LENGTH);
    uint32_t to_int = car.price_car() * x100;
    uint32_t net_price = htonl(to_int);
    peer.sendall(&net_price, QUANTITY);
}

void ServerProtocol::send_money(const uint32_t& amount) {
    uint32_t net_money = htonl(amount);
    peer.sendall(&net_money, QUANTITY);
}

void ServerProtocol::send_error_message(const std::string& msg) {
    send_length(msg.size());
    peer.sendall(msg.data(), msg.size());
}

void ServerProtocol::send_action_code(const uint8_t& code) { peer.sendall(&code, ACTION_CODE); }

void ServerProtocol::send_length(const uint16_t& length) {
    uint16_t raw_length = htons(length);
    peer.sendall(&raw_length, LENGTH);
}

uint8_t ServerProtocol::receive_code() {
    uint8_t code;
    if (!peer.recvall(&code, ACTION_CODE)) {
        return 0;
    }
    return code;
}

std::string ServerProtocol::receive_message() {
    uint16_t raw_length;
    peer.recvall(&raw_length, LENGTH);
    uint16_t length = ntohs(raw_length);
    std::string data(length, '\0');
    peer.recvall(&data[0], length);
    return data;
}

bool ServerProtocol::is_close() {
    return peer.is_stream_recv_closed() || peer.is_stream_send_closed();
}
