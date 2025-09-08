#ifndef MESSAGE_H
#define MESSAGE_H
#include <cstdint>
#include <string>

struct Message {
    uint8_t code;
    uint16_t length;
    std::string data;
};

#endif
