#ifndef CAR_H
#define CAR_H


#include <cstdint>


class Car {


    uint8_t nitro_counter;
    bool nitro_active;

public:
    Car(const Car&) = delete;
    Car& operator=(const Car&) = delete;

    Car();

    bool is_nitro_active() const;
    void activate_nitro(uint8_t duration);
    bool update_nitro();
};


#endif
