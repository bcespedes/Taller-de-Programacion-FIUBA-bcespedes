#include "client_handler.h"

#include <utility>

#include "../common_src/console_logger.h"
#include "../common_src/liberror.h"


ClientHandler::ClientHandler(Socket&& socket, GameMonitor& game_monitor):
        client_socket(std::move(socket)),
        server_protocol(client_socket),
        game_monitor(game_monitor),
        client_id(game_monitor.get_client_id()),
        sender(server_protocol, game_monitor, client_id),
        receiver(server_protocol, game_monitor, client_id) {

    receiver.start();
    sender.start();
}


bool ClientHandler::is_alive() const { return sender.is_alive() && receiver.is_alive(); }


void ClientHandler::stop() {

    try {

        server_protocol.stop();
    } catch (const LibError&) {}

    sender.stop();
    receiver.stop();

    sender.join();
    receiver.join();

    game_monitor.remove_client(client_id);
}


ClientHandler::~ClientHandler() {

    try {

        stop();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(CLIENT_HANDLER, EXCEPTION_IN_DESTRUCTOR, e.what());
    }
}
