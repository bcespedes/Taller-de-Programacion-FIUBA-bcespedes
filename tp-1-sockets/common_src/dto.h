#ifndef DTO_H
#define DTO_H


#include <cstdint>
#include <string>
#include <utility>
#include <vector>


struct CarDTO {


    const std::string name;
    const uint16_t year;
    const uint32_t price;

    explicit CarDTO(std::string name = "", const uint16_t year = 0, const uint32_t price = 0):
            name(std::move(name)), year(year), price(price) {}
};


struct BoughtCarDTO {


    const CarDTO car;
    const uint32_t remaining_money;

    explicit BoughtCarDTO(CarDTO car, const uint32_t remaining_money = 0):
            car(std::move(car)), remaining_money(remaining_money) {}
};


struct MarketDTO {


    const std::vector<CarDTO> cars;
    const uint16_t size;

    explicit MarketDTO(std::vector<CarDTO> cars = {}):
            cars(std::move(cars)), size(this->cars.size()) {}
};


struct ErrorDTO {


    const std::string message;

    explicit ErrorDTO(std::string message = ""): message(std::move(message)) {}
};


struct PlayerDTO {


    const std::string username;
    const uint32_t balance;

    explicit PlayerDTO(std::string username = "", const uint32_t balance = 0):
            username(std::move(username)), balance(balance) {}
    explicit PlayerDTO(const uint32_t balance): username(""), balance(balance) {}
};


#endif
