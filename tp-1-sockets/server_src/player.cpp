#include "player.h"


Player::Player():
        username(""),
        initial_balance(0),
        current_balance(initial_balance),
        current_car(std::nullopt) {}


const std::string& Player::get_username() const { return this->username; }

uint32_t Player::get_current_balance() const { return this->current_balance; }

bool Player::has_car() const { return this->current_car.has_value(); }


void Player::set_username(const std::string& other_username) { this->username = other_username; }

void Player::set_initial_balance(const uint32_t other_initial_balance) {

    this->initial_balance = other_initial_balance;
    this->current_balance = this->initial_balance;
}


bool Player::can_afford(const uint32_t price) const { return this->current_balance >= price; }

bool Player::buy_car(const Car& car) {

    if (!can_afford(car.get_price()))
        return false;

    this->current_balance -= car.get_price();
    this->current_car.emplace(car.get_name(), car.get_year(), car.get_price());
    return true;
}


PlayerDTO Player::create_player_dto() const { return PlayerDTO(username); }

CarDTO Player::create_car_dto() const { return this->current_car.value().create_dto(); }

BoughtCarDTO Player::create_bought_car_dto(const Car& car) const {

    return BoughtCarDTO(car.create_dto(), this->current_balance);
}
