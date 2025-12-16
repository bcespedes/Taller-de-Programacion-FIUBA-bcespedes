#ifndef GAME_STATUS_DTO
#define GAME_STATUS_DTO


#include <cstdint>


struct GameStatusDTO {


    const uint16_t cars_with_nitro;
    const bool nitro_status;


    explicit GameStatusDTO(uint16_t cars_with_nitro = 0, bool nitro_status = false);
};


#endif
