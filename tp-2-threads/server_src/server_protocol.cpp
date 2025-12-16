#include "server_protocol.h"


ClientRequest ServerProtocol::convert_byte_to_request(const uint8_t byte) const {

    switch (byte) {

        case NO_REQUEST:
            return ClientRequest::NO_REQUEST;
        case NITRO_ACTIVATE:
            return ClientRequest::NITRO_ACTIVATE;
        default:
            return ClientRequest::UNKNOWN;
    }
}


void ServerProtocol::send_server_message(const GameStatusDTO& game_status_dto) {

    add_uint8_to_buffer(GAME_UPDATE);
    add_uint16_to_buffer(game_status_dto.cars_with_nitro);
    const uint8_t nitro_status = game_status_dto.nitro_status ? NITRO_ACTIVATED : NITRO_EXPIRED;
    add_uint8_to_buffer(nitro_status);

    send_buffer();
}


ClientRequest ServerProtocol::receive_client_request() const {

    const uint8_t byte = recv_message();

    return convert_byte_to_request(byte);
}
