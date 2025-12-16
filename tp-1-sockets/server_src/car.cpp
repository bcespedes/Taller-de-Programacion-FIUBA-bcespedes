#include "car.h"

#include <utility>


Car::Car(const std::string& name, const uint16_t year, const uint32_t price):
        name(name), year(year), price(price) {}

Car::Car(Car&& other) noexcept: name(std::move(other.name)), year(other.year), price(other.price) {}


const std::string& Car::get_name() const { return this->name; }

uint16_t Car::get_year() const { return this->year; }

uint32_t Car::get_price() const { return this->price; }

CarDTO Car::create_dto() const { return CarDTO(this->name, this->year, this->price); }
