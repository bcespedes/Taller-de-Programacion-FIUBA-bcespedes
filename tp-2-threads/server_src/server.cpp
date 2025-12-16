#include "server.h"

#include <iostream>

#include "../common_src/console_logger.h"
#include "../common_src/constants.h"


Server::Server(const std::string& port):
        game_loop(game_monitor), server_acceptor(port, game_monitor) {}


void Server::run() {

    try {

        game_loop.start();
        server_acceptor.start();

        while (std::cin.get() != SERVER_CMD_EXIT) {}

    } catch (const std::exception& e) {

        ConsoleLogger().log_error(SERVER, EXCEPTION, e.what());
    }
}

void Server::stop() {

    server_acceptor.stop();
    game_loop.stop();

    server_acceptor.join();
    game_loop.join();
}


Server::~Server() {

    try {

        stop();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(SERVER, EXCEPTION_IN_DESTRUCTOR, e.what());
    }
}
