#include "car.h"


Car::Car(): nitro_counter(0), nitro_active(false) {}


bool Car::is_nitro_active() const { return nitro_active; }

void Car::activate_nitro(const uint8_t duration) {

    if (!nitro_active) {

        nitro_counter = duration;
        nitro_active = true;
    }
}

bool Car::update_nitro() {

    if (nitro_active && nitro_counter > 0) {

        nitro_counter--;
        if (nitro_counter == 0) {

            nitro_active = false;
            return true;
        }
    }
    return false;
}
