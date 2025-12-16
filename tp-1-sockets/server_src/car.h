#ifndef CAR_H
#define CAR_H


#include <cstdint>
#include <string>

#include "../common_src/dto.h"


class Car {


    std::string name;
    uint16_t year;
    uint32_t price;


public:
    Car(const Car& other) = delete;
    Car& operator=(const Car& other) = delete;

    explicit Car(const std::string& name, uint16_t year, uint32_t price);
    Car(Car&& other) noexcept;

    const std::string& get_name() const;
    uint16_t get_year() const;
    uint32_t get_price() const;

    CarDTO create_dto() const;
};


#endif
