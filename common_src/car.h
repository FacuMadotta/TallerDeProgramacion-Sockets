#ifndef CAR_H
#define CAR_H
#include <cstdint>
#include <string>

class Car {
private:
    std::string name;
    uint16_t year;
    float price;

public:
    Car(const std::string& name, const uint16_t& year, const float& price);

    const std::string& name_car() const;
    uint16_t year_car() const;
    float price_car() const;
};

#endif
