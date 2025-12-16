#include "game_loop.h"

#include <chrono>

#include "../common_src/console_logger.h"
#include "../common_src/constants.h"


GameLoop::GameLoop(GameMonitor& game_monitor):
        command_queue(GAME_LOOP_QUEUE_SIZE), game_monitor(game_monitor) {

    game_monitor.register_command_queue(command_queue);

    command_handlers = {
            {ClientRequest::NITRO_ACTIVATE,
             [this](const GameCommand& game_command) { handle_nitro_activation(game_command); }},
            {ClientRequest::NO_REQUEST,
             [this](const GameCommand& game_command) { handle_disconnection(game_command); }}};
}


uint8_t GameLoop::count_active_nitros() const {

    uint8_t active_nitros = 0;

    for (auto& [client_id, car]: cars) {

        if (car.is_nitro_active())
            active_nitros++;
    }

    return active_nitros;
}

void GameLoop::remove_car(const uint32_t client_id) {

    const auto it = cars.find(client_id);

    if (it != cars.end())
        cars.erase(it);
}


void GameLoop::process_commands() {

    GameCommand game_command;

    while (command_queue.try_pop(game_command)) handle_command(game_command);
}

void GameLoop::handle_nitro_activation(const GameCommand& game_command) {

    if (auto& car = cars[game_command.get_client_id()]; !car.is_nitro_active()) {

        car.activate_nitro(NITRO_DURATION);
        game_monitor.broadcast(GameStatusDTO{count_active_nitros(), true});
        ConsoleLogger().print_nitro_status(CAR_HIT_NITRO);
    }
}

void GameLoop::handle_disconnection(const GameCommand& game_command) {

    remove_car(game_command.get_client_id());
}

void GameLoop::handle_command(const GameCommand& game_command) {

    const auto it = command_handlers.find(game_command.get_client_request());

    if (it != command_handlers.end())
        it->second(game_command);
}

void GameLoop::update_nitros() {

    for (auto& [client_id, car]: cars) {

        if (car.update_nitro()) {

            game_monitor.broadcast(GameStatusDTO{count_active_nitros(), false});
            ConsoleLogger().print_nitro_status(CAR_OUT_OF_JUICE);
        }
    }
}


void GameLoop::run() {

    try {

        while (should_keep_running()) {

            try {

                process_commands();
            } catch (const ClosedQueue&) {

                break;
            }
            update_nitros();
            std::this_thread::sleep_for(std::chrono::milliseconds(SLEEP_MS));
        }
    } catch (const ClosedQueue&) {}
}

void GameLoop::stop() {

    if (_keep_running)
        _keep_running = false;

    try {

        command_queue.close();
        cars.clear();
    } catch (const std::exception&) {}
}


GameLoop::~GameLoop() {

    try {

        GameLoop::stop();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(GAME_LOOP, EXCEPTION_IN_DESTRUCTOR, e.what());
    }
}
