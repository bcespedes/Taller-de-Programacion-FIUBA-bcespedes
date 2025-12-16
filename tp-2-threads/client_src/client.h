#ifndef CLIENT_H
#define CLIENT_H


#include <string>
#include <unordered_map>

#include "../common_src/socket.h"

#include "client_parser.h"
#include "client_protocol.h"


class Client {


    bool should_exit;
    Socket client_socket;
    ClientParser client_parser;
    ClientProtocol client_protocol;
    std::unordered_map<std::string_view, std::function<void()>> command_handlers;
    std::unordered_map<ServerResponse, std::function<void()>> response_handlers;

    void handle_nitro_command();

    void process_message();
    void process_game_update();
    void print_nitro_status(const GameStatusDTO& game_status_dto);
    void handle_read_command(int messages_to_read);

    void handle_exit_command();

    void execute_command();

    void stop();


public:
    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    explicit Client(const std::string& hostname, const std::string& port);

    void run();

    ~Client();
};


#endif
