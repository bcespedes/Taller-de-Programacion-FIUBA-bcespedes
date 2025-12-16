#include "client_protocol.h"


ServerResponse ClientProtocol::convert_byte_to_response(const uint8_t byte) const {

    switch (byte) {

        case NO_RESPONSE:
            return ServerResponse::NO_RESPONSE;
        case GAME_UPDATE:
            return ServerResponse::GAME_UPDATE;
        case NITRO_ACTIVATED:
            return ServerResponse::NITRO_ACTIVATED;
        case NITRO_EXPIRED:
            return ServerResponse::NITRO_EXPIRED;
        default:
            return ServerResponse::UNKNOWN;
    }
}


void ClientProtocol::send_nitro_activate() {

    add_uint8_to_buffer(NITRO_ACTIVATE);

    send_buffer();
}


GameStatusDTO ClientProtocol::recv_game_update() {

    const uint16_t cars_with_nitro = recv_uint16();

    if (const uint8_t nitro_status = recv_uint8(); nitro_status == NITRO_ACTIVATED)
        return GameStatusDTO(cars_with_nitro, true);

    return GameStatusDTO(cars_with_nitro, false);
}

ServerResponse ClientProtocol::receive_server_response() const {

    const uint8_t byte = recv_message();

    return convert_byte_to_response(byte);
}
