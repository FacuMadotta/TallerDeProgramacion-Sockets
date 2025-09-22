#include "player.h"
#define UNDEFINED_CAR Car("", 0, 0)

Player::Player(const uint32_t& current_money):
        current_money(current_money), current_car(UNDEFINED_CAR) {}


void Player::sub_money(const uint32_t& money) { current_money -= money; }

uint32_t Player::get_current_money() { return current_money; }

Car Player::get_current_car() { return current_car; }

void Player::set_new_car(const Car& car) { current_car = car; }
