#include "car_market.h"

#include <algorithm>


CarMarket::CarMarket() {}


void CarMarket::add_car(const std::string& name, uint16_t year, uint32_t price) {

    cars.emplace_back(name, year, price);
}


std::optional<std::reference_wrapper<const Car>> CarMarket::find_car(
        const std::string& name) const {

    const auto it = std::find_if(cars.begin(), cars.end(),
                                 [&](const Car& car) { return car.get_name() == name; });

    if (it != cars.end())
        return std::cref(*it);

    return std::nullopt;
}


MarketDTO CarMarket::create_dto() const {

    std::vector<CarDTO> cars_dto;

    std::transform(cars.begin(), cars.end(), std::back_inserter(cars_dto),
                   [](const auto& car) { return car.create_dto(); });

    return MarketDTO(cars_dto);
}
