#ifndef CAR_MARKET_H
#define CAR_MARKET_H


#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "../common_src/dto.h"

#include "car.h"


class CarMarket {


    std::vector<Car> cars;


public:
    CarMarket(const CarMarket&) = delete;
    CarMarket& operator=(const CarMarket&) = delete;

    CarMarket();

    void add_car(const std::string& name, uint16_t year, uint32_t price);

    std::optional<std::reference_wrapper<const Car>> find_car(const std::string& name) const;

    MarketDTO create_dto() const;
};


#endif
