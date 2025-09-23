#include "car.h"

Car::Car(const std::string& name, const uint16_t& year, const float& price):
        name(name), year(year), price(price) {}

const std::string& Car::name_car() const { return name; }

uint16_t Car::year_car() const { return year; }

float Car::price_car() const { return price; }
