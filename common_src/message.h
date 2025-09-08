#ifndef MESSAGE_H
#define MESSAGE_H
#include <string>
#include <cstdint>

struct Message
{
    uint8_t code;
    uint16_t length;
    std::string data;
};

#endif