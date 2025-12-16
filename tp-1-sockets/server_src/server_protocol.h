#ifndef SERVER_PROTOCOL_H
#define SERVER_PROTOCOL_H


#include <string>

#include "../common_src/dto.h"
#include "../common_src/protocol.h"


enum class ClientRequest {

    NO_REQUEST,
    SEND_USERNAME,
    SEND_CURRENT_CAR,
    GET_MARKET_INFO,
    BUY_CAR,
    UNKNOWN
};


class ServerProtocol final: public Protocol {


    Socket server_socket;

    static ClientRequest convert_byte_to_request(uint8_t byte);


public:
    ServerProtocol(const ServerProtocol& other) = delete;
    ServerProtocol& operator=(const ServerProtocol& other) = delete;

    explicit ServerProtocol(const std::string& port);

    ClientRequest receive_next_request() const;
    void accept_client();
    bool is_client_disconnected() const;

    void send_initial_balance(const PlayerDTO& player);
    void send_current_car(const CarDTO& car);
    void send_market_info(const MarketDTO& market);
    void send_car_bought(const BoughtCarDTO& bought_car);
    void send_error_message(const ErrorDTO& error);

    PlayerDTO recv_username();
    CarDTO recv_buy_car();
};


#endif
