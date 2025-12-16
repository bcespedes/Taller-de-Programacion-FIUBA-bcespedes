#ifndef CLIENT_PROTOCOL_H
#define CLIENT_PROTOCOL_H


#include "../common_src/game_status_dto.h"
#include "../common_src/protocol.h"

#include "server_response.h"


class ClientProtocol final: public Protocol {


    ServerResponse convert_byte_to_response(uint8_t byte) const;


public:
    ClientProtocol(const ClientProtocol&) = delete;
    ClientProtocol& operator=(const ClientProtocol&) = delete;

    using Protocol::Protocol;

    void send_nitro_activate();

    ServerResponse receive_server_response() const;

    GameStatusDTO recv_game_update();
};


#endif
