#include "client.h"

#include <iostream>

#include "../common_src/console_logger.h"
#include "../common_src/constants.h"
#include "../common_src/liberror.h"


Client::Client(const std::string& hostname, const std::string& port):
        should_exit(false),
        client_socket(hostname.c_str(), port.c_str()),
        client_protocol(client_socket) {

    command_handlers = {
            {CLIENT_CMD_NITRO, [this] { handle_nitro_command(); }},
            {CLIENT_CMD_READ, [this] { handle_read_command(client_parser.get_parameter()); }},
            {CLIENT_CMD_EXIT, [this] { handle_exit_command(); }}};

    response_handlers = {{ServerResponse::GAME_UPDATE, [this] { process_game_update(); }},
                         {ServerResponse::NO_RESPONSE,
                          [this] {
                              ConsoleLogger().log_error(CLIENT, ERROR_SERVER_DISCONNECTED);
                              should_exit = true;
                          }},
                         {ServerResponse::UNKNOWN,
                          [] { ConsoleLogger().log_error(CLIENT, ERROR_INVALID_PROTOCOL); }}};
}


void Client::handle_nitro_command() { client_protocol.send_nitro_activate(); }


void Client::process_message() {

    const ServerResponse server_response = client_protocol.receive_server_response();

    const auto it = response_handlers.find(server_response);

    if (it != response_handlers.end())
        it->second();
}

void Client::process_game_update() {

    const GameStatusDTO& game_status_dto = client_protocol.recv_game_update();

    print_nitro_status(game_status_dto);
}

void Client::print_nitro_status(const GameStatusDTO& game_status_dto) {

    if (game_status_dto.nitro_status)
        ConsoleLogger().print_nitro_status(CAR_HIT_NITRO);
    else
        ConsoleLogger().print_nitro_status(CAR_OUT_OF_JUICE);
}

void Client::handle_read_command(const int messages_to_read) {

    for (int i = 0; i < messages_to_read; i++) process_message();
}


void Client::handle_exit_command() { should_exit = true; }


void Client::execute_command() {

    const std::string_view command = client_parser.get_command();

    const auto it = command_handlers.find(command);

    if (it != command_handlers.end())
        it->second();
    else
        ConsoleLogger().log_error(CLIENT, ERROR_INVALID_COMMAND);
}


void Client::run() {

    try {

        std::string command_line;

        while (!should_exit && std::getline(std::cin, command_line)) {

            if (client_parser.parse_command_line(command_line))
                execute_command();
        }

    } catch (const std::exception&) {

        ConsoleLogger().log_error(CLIENT, EXCEPTION);
    }
}


void Client::stop() {

    should_exit = true;

    try {

        client_protocol.stop();
    } catch (const LibError&) {}
}


Client::~Client() {

    try {

        stop();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(CLIENT, EXCEPTION_IN_DESTRUCTOR, e.what());
    }
}
