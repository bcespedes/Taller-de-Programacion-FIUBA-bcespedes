#include "client_protocol.h"

#include <vector>


ClientProtocol::ClientProtocol(const std::string& hostname, const std::string& port):
        Protocol(client_socket), client_socket(hostname.c_str(), port.c_str()) {}


ServerResponse ClientProtocol::convert_byte_to_response(const uint8_t byte) const {

    switch (byte) {

        case SEND_INITIAL_BALANCE:
            return ServerResponse::SEND_INITIAL_BALANCE;
        case GET_CURRENT_CAR:
            return ServerResponse::GET_CURRENT_CAR;
        case SEND_MARKET_INFO:
            return ServerResponse::SEND_MARKET_INFO;
        case SEND_CAR_BOUGHT:
            return ServerResponse::SEND_CAR_BOUGHT;
        case SEND_ERROR_MESSAGE:
            return ServerResponse::SEND_ERROR_MESSAGE;
        default:
            return ServerResponse::UNKNOWN;
    }
}


ServerResponse ClientProtocol::receive_server_response() const {

    const uint8_t byte = recv_response_command();

    return convert_byte_to_response(byte);
}


void ClientProtocol::send_username(const PlayerDTO& player) {

    add_uint8_to_buffer(SEND_USERNAME);
    add_string_to_buffer(player.username);

    send_buffer();
}

void ClientProtocol::send_current_car() {

    add_uint8_to_buffer(SEND_CURRENT_CAR);

    send_buffer();
}

void ClientProtocol::send_get_market_info() {

    add_uint8_to_buffer(GET_MARKET_INFO);

    send_buffer();
}

void ClientProtocol::send_buy_car(const CarDTO& car) {

    add_uint8_to_buffer(BUY_CAR);
    add_string_to_buffer(car.name);

    send_buffer();
}


PlayerDTO ClientProtocol::recv_initial_balance() {

    uint8_t command = 0;

    socket.recvall(&command, sizeof(command));
    const uint32_t initial_balance = recv_uint32();

    return PlayerDTO(initial_balance);
}

CarDTO ClientProtocol::recv_current_car() {

    const std::string name = recv_string();
    const uint16_t year = recv_uint16();
    const uint32_t price = recv_uint32() / CONVERSION_FACTOR;

    return CarDTO(name, year, price);
}

MarketDTO ClientProtocol::recv_market_info() {

    const uint16_t market_size = recv_uint16();
    std::vector<CarDTO> cars;

    for (uint16_t i = 0; i < market_size; i++) {

        const std::string name = recv_string();
        const uint16_t year = recv_uint16();
        const uint32_t price = recv_uint32() / CONVERSION_FACTOR;

        cars.push_back(CarDTO(name, year, price));
    }

    return MarketDTO(cars);
}

BoughtCarDTO ClientProtocol::recv_car_bought() {

    const std::string bought_car_name = recv_string();
    const uint16_t year = recv_uint16();
    const uint32_t price = recv_uint32() / CONVERSION_FACTOR;
    const uint32_t remaining_money = recv_uint32();

    const CarDTO car(bought_car_name, year, price);

    return BoughtCarDTO(car, remaining_money);
}

ErrorDTO ClientProtocol::recv_error_message() {

    const std::string error_message = recv_string();

    return ErrorDTO(error_message);
}
