#include "receiver.h"

#include "../common_src/console_logger.h"
#include "../common_src/liberror.h"


Receiver::Receiver(ServerProtocol& server_protocol, GameMonitor& game_monitor,
                   const uint32_t client_id):
        server_protocol(server_protocol), game_monitor(game_monitor), client_id(client_id) {


    request_handlers = {{ClientRequest::NITRO_ACTIVATE,
                         [this] {
                             this->game_monitor.add_command(
                                     GameCommand(this->client_id, ClientRequest::NITRO_ACTIVATE));
                         }},
                        {ClientRequest::NO_REQUEST, [this] { Receiver::stop(); }},
                        {ClientRequest::UNKNOWN,
                         [] { ConsoleLogger().log_error(RECEIVER, ERROR_INVALID_PROTOCOL); }}};
}


void Receiver::run() {

    try {

        while (should_keep_running()) {

            const ClientRequest client_request = server_protocol.receive_client_request();

            const auto it = request_handlers.find(client_request);

            if (it != request_handlers.end())
                it->second();
        }
    } catch (const LibError&) {

    } catch (const std::exception& e) {

        ConsoleLogger().log_error(RECEIVER, EXCEPTION, e.what());
    }
}


void Receiver::stop() {

    if (_keep_running) {

        _keep_running = false;
        game_monitor.add_command(GameCommand(client_id, ClientRequest::NO_REQUEST));
    }
}

Receiver::~Receiver() {

    try {

        Receiver::stop();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(RECEIVER, EXCEPTION_IN_DESTRUCTOR, e.what());
    }
}
