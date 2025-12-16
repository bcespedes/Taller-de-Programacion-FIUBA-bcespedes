#ifndef CLIENT_PROTOCOL_H
#define CLIENT_PROTOCOL_H


#include <string>

#include "../common_src/dto.h"
#include "../common_src/protocol.h"


enum class ServerResponse {

    SEND_INITIAL_BALANCE,
    GET_CURRENT_CAR,
    SEND_MARKET_INFO,
    SEND_CAR_BOUGHT,
    SEND_ERROR_MESSAGE,
    UNKNOWN
};


class ClientProtocol final: public Protocol {


    Socket client_socket;

    ServerResponse convert_byte_to_response(uint8_t byte) const;


public:
    ClientProtocol(const ClientProtocol& other) = delete;
    ClientProtocol& operator=(const ClientProtocol& other) = delete;

    explicit ClientProtocol(const std::string& hostname, const std::string& port);

    ServerResponse receive_server_response() const;

    void send_username(const PlayerDTO& player);
    void send_current_car();
    void send_get_market_info();
    void send_buy_car(const CarDTO& car);

    PlayerDTO recv_initial_balance();
    CarDTO recv_current_car();
    MarketDTO recv_market_info();
    BoughtCarDTO recv_car_bought();
    ErrorDTO recv_error_message();
};


#endif
