#include "client_protocol.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

#include <arpa/inet.h>

#define ACTION_CODE 1
#define LENGTH 2
#define QUANTITY 4
#define INT_TO_FLOAT 100.0f

ClientProtocol::ClientProtocol(const std::string& host, const std::string& servname):
        socket(host.c_str(), servname.c_str()) {}

void ClientProtocol::send_message(const uint8_t& code) {
    socket.sendall(&code, ACTION_CODE);
}

void ClientProtocol::send_message(const uint8_t& code, const std::string& data) {
    send_message(code);
    uint16_t raw_length = htons(data.size());
    socket.sendall(&raw_length, LENGTH);
    socket.sendall(data.data(), data.size());
}

std::string ClientProtocol::recv_string() {
    uint16_t length = receive_length();
    std::string data(length, '\0');
    socket.recvall(&data[0], length);
    return data;
}

Car ClientProtocol::recv_car() {
    std::string name = recv_string();
    uint32_t net_price;
    uint16_t year = receive_length();
    socket.recvall(&net_price, QUANTITY);
    uint32_t price = ntohl(net_price);
    float price_float = price / INT_TO_FLOAT;
    return Car(name, year, price_float);
}

std::string ClientProtocol::receive_money() {
    uint32_t net_money;
    socket.recvall(&net_money, QUANTITY);
    uint32_t money = ntohl(net_money);
    return std::to_string(money);   
}

uint16_t ClientProtocol::receive_length(){
    uint16_t net_count;
    socket.recvall(&net_count, LENGTH);
    return ntohs(net_count);
}

uint8_t ClientProtocol::receive_code() {
    uint8_t code;
    socket.recvall(&code, ACTION_CODE);
    return code;
}
