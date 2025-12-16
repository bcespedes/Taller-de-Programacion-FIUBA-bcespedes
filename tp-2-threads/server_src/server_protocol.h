#ifndef SERVER_PROTOCOL_h
#define SERVER_PROTOCOL_h


#include "../common_src/game_status_dto.h"
#include "../common_src/protocol.h"

#include "client_request.h"


class ServerProtocol final: public Protocol {


    ClientRequest convert_byte_to_request(uint8_t byte) const;


public:
    ServerProtocol(const ServerProtocol&) = delete;
    ServerProtocol& operator=(const ServerProtocol&) = delete;

    using Protocol::Protocol;

    void send_server_message(const GameStatusDTO& game_status_dto);

    ClientRequest receive_client_request() const;
};


#endif
