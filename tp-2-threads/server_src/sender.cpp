#include "sender.h"

#include "../common_src/console_logger.h"
#include "../common_src/constants.h"
#include "../common_src/liberror.h"


Sender::Sender(ServerProtocol& server_protocol, GameMonitor& game_monitor,
               const uint32_t client_id):
        server_protocol(server_protocol),
        game_monitor(game_monitor),
        client_id(client_id),
        client_message_queue(game_monitor.register_client(client_id)) {}


void Sender::run() {

    try {

        while (should_keep_running()) {

            try {

                const GameStatusDTO& game_status_dto = client_message_queue.pop();
                server_protocol.send_server_message(game_status_dto);
            } catch (const ClosedQueue&) {

                break;
            }
        }
    } catch (const LibError&) {

    } catch (const std::exception& e) {

        ConsoleLogger().log_error(SENDER, EXCEPTION, e.what());
    }
}

void Sender::stop() {

    if (_keep_running) {

        _keep_running = false;
        game_monitor.unregister_client(client_id);
    }
}


Sender::~Sender() {

    try {

        Sender::stop();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(SENDER, EXCEPTION_IN_DESTRUCTOR, e.what());
    }
}
