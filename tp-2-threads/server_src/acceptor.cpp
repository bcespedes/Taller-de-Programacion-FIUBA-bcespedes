#include "acceptor.h"

#include <utility>

#include "../common_src/console_logger.h"
#include "../common_src/liberror.h"


Acceptor::Acceptor(const std::string& port, GameMonitor& game_monitor):
        acceptor_socket(port.c_str()), game_monitor(game_monitor) {}


void Acceptor::run() {

    while (should_keep_running()) {

        try {

            Socket socket = acceptor_socket.accept();
            auto client = std::make_unique<ClientHandler>(std::move(socket), game_monitor);
            clients.push_back(std::move(client));
            reap();
        } catch (const std::exception& e) {

            if (!should_keep_running())
                break;
            ConsoleLogger().log_error(ACCEPTOR, EXCEPTION, e.what());
        }
    }
}


void Acceptor::reap() {

    clients.remove_if([](const std::unique_ptr<ClientHandler>& client) {
        if (!client->is_alive())
            return true;

        return false;
    });
}


void Acceptor::stop() {

    _keep_running = false;
    try {

        acceptor_socket.shutdown(SHUT_RDWR);
        acceptor_socket.close();
    } catch (const LibError&) {}

    clients.clear();
}


Acceptor::~Acceptor() {

    try {

        Acceptor::stop();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(ACCEPTOR, EXCEPTION_IN_DESTRUCTOR, e.what());
    }
}
