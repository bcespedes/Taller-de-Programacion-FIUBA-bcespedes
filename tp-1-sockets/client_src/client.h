#ifndef CLIENT_H
#define CLIENT_H


#include <iomanip>
#include <string>

#include "client_parser.h"
#include "client_protocol.h"


class Client {


    ClientProtocol client_protocol;
    ClientParser client_parser;

    void execute_command(const ClientCommand& client_command);
    void run_client_loop();

    void request_send_initial_balance(const std::string& username);
    void request_get_current_car();
    void request_get_market_info();
    void request_buy_car(const std::string& car_name);
    void request_send_error_message();


public:
    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    explicit Client(const std::string& hostname, const std::string& port,
                    const std::string& filename);

    bool load_commands();
    void start();
};


#endif
