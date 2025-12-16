#ifndef PLAYER_H
#define PLAYER_H


#include <cstdint>
#include <optional>
#include <string>

#include "../common_src/dto.h"

#include "car.h"


class Player {


    std::string username;
    uint32_t initial_balance;
    uint32_t current_balance;
    std::optional<Car> current_car;


public:
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    Player();

    const std::string& get_username() const;
    uint32_t get_current_balance() const;
    bool has_car() const;

    void set_username(const std::string& other_username);
    void set_initial_balance(uint32_t other_initial_balance);

    bool can_afford(uint32_t price) const;
    bool buy_car(const Car& car);

    PlayerDTO create_player_dto() const;
    CarDTO create_car_dto() const;
    BoughtCarDTO create_bought_car_dto(const Car& car) const;
};


#endif
