#include "car.h"

#include <iomanip>
#include <sstream>

#define YEAR ", year: "
#define PRICE ", price: "
#define PRECISION_FLOAT 2

Car::Car(const std::string& name, const uint16_t& year, const float& price):
        name(name), year(year), price(price) {}

const std::string& Car::name_car() const { return name; }

uint16_t Car::year_car() const { return year; }

float Car::price_car() const { return price; }

std::string Car::get_string_car() {
    std::ostringstream car_str;
    car_str << this->name << YEAR << this->year << PRICE << float_to_str(this->price);
    return car_str.str();
}

std::string Car::float_to_str(const float& number) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(PRECISION_FLOAT) << number;
    return oss.str();
}
