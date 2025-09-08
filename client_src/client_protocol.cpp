#include "client_protocol.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

#include <arpa/inet.h>

#define ACTION_CODE 1
#define LENGTH 2
#define QUANTITY 4
#define PRECISION_FLOAT 2
#define INT_TO_FLOAT 100.0f
#define SPACE " "

ClientProtocol::ClientProtocol(const std::string& host, const std::string& servname):
        socket(host.c_str(), servname.c_str()) {}

std::string ClientProtocol::recv_string() {
    uint16_t net_length;
    socket.recvall(&net_length, LENGTH);
    uint16_t length = ntohs(net_length);
    std::string data(length, '\0');
    socket.recvall(&data[0], length);
    return data;
}

Car ClientProtocol::recv_car() {
    uint16_t net_year;
    uint32_t net_price;
    socket.recvall(&net_year, LENGTH);
    socket.recvall(&net_price, QUANTITY);
    uint16_t year = ntohs(net_year);
    uint32_t price = ntohl(net_price);
    float price_float = price / INT_TO_FLOAT;
    return Car("", year, price_float);
}

std::string ClientProtocol::float_to_str(float number) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(PRECISION_FLOAT) << number;
    return oss.str();
}

std::string ClientProtocol::serialize_car(const std::string& name, const uint16_t& year,
                                          const std::string& price, const uint32_t& money) {
    std::ostringstream oss;
    oss << name << SPACE << year << SPACE << price << SPACE << money;
    return oss.str();
}

void ClientProtocol::send_message(const uint8_t& code) {
    Message new_message;
    new_message.code = code;
    socket.sendall(&new_message.code, ACTION_CODE);
}

void ClientProtocol::send_message(const uint8_t& code, const std::string& data) {
    Message new_message;
    send_message(code);
    new_message.data = data;
    new_message.length = new_message.data.size();
    uint16_t raw_length = htons(new_message.length);
    socket.sendall(&raw_length, LENGTH);
    socket.sendall(new_message.data.data(), new_message.data.size());
}

Message ClientProtocol::receive_message() {
    Message msg;
    socket.recvall(&msg.code, ACTION_CODE);
    switch (msg.code) {
        case SEND_INITIAL_MONEY: {
            uint32_t net_money;
            socket.recvall(&net_money, QUANTITY);
            uint32_t money = ntohl(net_money);
            msg.data = std::to_string(money);
            break;
        }
        case SEND_CURRENT_CAR: {
            std::string name_car = recv_string();
            Car car = recv_car();
            std::string price = float_to_str(car.price_car());
            msg.data = serialize_car(name_car, car.year_car(), price, 0);
            break;
        }
        case SEND_CAR_BOUGHT: {
            std::string name_car = recv_string();
            Car car = recv_car();
            uint32_t remain_money;
            socket.recvall(&remain_money, QUANTITY);
            uint32_t money = ntohl(remain_money);
            std::string price = float_to_str(car.price_car());
            msg.data = serialize_car(name_car, car.year_car(), price, money);
            break;
        }
        case SEND_MARKET_INFO: {
            uint16_t net_count;
            socket.recvall(&net_count, LENGTH);
            uint16_t car_count = ntohs(net_count);
            for (uint16_t i = 0; i < car_count; i++) {
                std::string name_car = recv_string();
                Car car = recv_car();
                std::string price = float_to_str(car.price_car());
                msg.data += serialize_car(name_car, car.year_car(), price, 0) + "\n";
            }
            break;
        }
        case SEND_ERROR_MESSAGE: {
            msg.data = recv_string();
            break;
        }
        default:
            break;
    }

    return msg;
}
