#include "server_protocol.h"


ServerProtocol::ServerProtocol(const std::string& port):
        Protocol(server_socket), server_socket(port.c_str()) {}


ClientRequest ServerProtocol::convert_byte_to_request(const uint8_t byte) {

    switch (byte) {

        case NO_REQUEST:
            return ClientRequest::NO_REQUEST;
        case SEND_USERNAME:
            return ClientRequest::SEND_USERNAME;
        case SEND_CURRENT_CAR:
            return ClientRequest::SEND_CURRENT_CAR;
        case GET_MARKET_INFO:
            return ClientRequest::GET_MARKET_INFO;
        case BUY_CAR:
            return ClientRequest::BUY_CAR;
        default:
            return ClientRequest::UNKNOWN;
    }
}


ClientRequest ServerProtocol::receive_next_request() const {

    const uint8_t byte = recv_response_command();

    return convert_byte_to_request(byte);
}

void ServerProtocol::accept_client() { this->server_socket = this->server_socket.accept(); }

bool ServerProtocol::is_client_disconnected() const {
    return this->server_socket.is_stream_recv_closed() ||
           this->server_socket.is_stream_send_closed();
}


void ServerProtocol::send_initial_balance(const PlayerDTO& player) {

    add_uint8_to_buffer(SEND_INITIAL_BALANCE);
    add_uint32_to_buffer(player.balance);

    send_buffer();
}

void ServerProtocol::send_current_car(const CarDTO& car) {

    add_uint8_to_buffer(GET_CURRENT_CAR);
    add_string_to_buffer(car.name);
    add_uint16_to_buffer(car.year);
    add_uint32_to_buffer(car.price * CONVERSION_FACTOR);

    send_buffer();
}

void ServerProtocol::send_market_info(const MarketDTO& market) {

    add_uint8_to_buffer(SEND_MARKET_INFO);
    add_uint16_to_buffer(market.size);

    for (const auto& car: market.cars) {
        add_string_to_buffer(car.name);
        add_uint16_to_buffer(car.year);
        add_uint32_to_buffer(car.price * CONVERSION_FACTOR);
    }

    send_buffer();
}

void ServerProtocol::send_car_bought(const BoughtCarDTO& bought_car) {

    add_uint8_to_buffer(SEND_CAR_BOUGHT);

    const CarDTO& car = bought_car.car;
    add_string_to_buffer(car.name);
    add_uint16_to_buffer(car.year);
    add_uint32_to_buffer(car.price * CONVERSION_FACTOR);
    add_uint32_to_buffer(bought_car.remaining_money);

    send_buffer();
}

void ServerProtocol::send_error_message(const ErrorDTO& error) {

    add_uint8_to_buffer(SEND_ERROR_MESSAGE);
    add_string_to_buffer(error.message);

    send_buffer();
}


PlayerDTO ServerProtocol::recv_username() {

    const std::string username = recv_string();
    PlayerDTO player(username);

    return player;
}

CarDTO ServerProtocol::recv_buy_car() {

    const std::string name = recv_string();
    CarDTO car(name);

    return car;
}
