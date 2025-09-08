#ifndef PLAYER_H
#define PLAYER_H
#include <cstdint>
#include <string>

#include "car.h"

class Player {
private:
    uint32_t current_money;
    Car current_car;

public:
    explicit Player(uint32_t current_money);

    void sub_money(uint32_t money);
    uint32_t get_current_money();
    Car get_current_car();
    void set_new_car(const Car& car);
};

#endif
