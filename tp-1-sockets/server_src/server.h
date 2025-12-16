#ifndef SERVER_H
#define SERVER_H


#include <string>

#include "server_parser.h"
#include "server_protocol.h"


class Server {


    ServerProtocol server_protocol;
    ServerParser server_parser;
    CarMarket market;
    Player player;

    void execute_command(ClientRequest client_request);
    void run_server_loop();

    void answer_send_initial_balance_request();
    void answer_get_current_car_request();
    void answer_get_market_info_request();
    void answer_buy_car_request();
    void answer_send_error_message_request(const std::string_view& error_description);


public:
    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    explicit Server(const std::string& port, const std::string& filename);

    bool load_commands();
    void start();
};


#endif
