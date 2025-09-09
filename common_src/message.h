#ifndef MESSAGE_H
#define MESSAGE_H
#include <cstdint>
#include <string>

struct Message {
    uint8_t code = 0;
    uint16_t length = 0;
    std::string data = "";
};

#endif
