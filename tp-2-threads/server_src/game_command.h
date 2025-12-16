#ifndef GAME_COMMAND_H
#define GAME_COMMAND_H


#include <cstdint>

#include "client_request.h"


class GameCommand {


    uint32_t client_id;
    ClientRequest client_request;


public:
    GameCommand();
    explicit GameCommand(uint32_t client_id, const ClientRequest& client_request);

    uint32_t get_client_id() const;
    ClientRequest get_client_request() const;
};


#endif
