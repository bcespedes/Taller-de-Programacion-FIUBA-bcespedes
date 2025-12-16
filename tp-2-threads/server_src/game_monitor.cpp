#include "game_monitor.h"

#include <algorithm>
#include <utility>

#include "../common_src/console_logger.h"
#include "../common_src/constants.h"


uint32_t GameMonitor::get_client_id() {

    std::lock_guard lock(mtx);

    return next_client_id++;
}

Queue<GameStatusDTO>& GameMonitor::register_client(const uint32_t client_id) {

    std::lock_guard lock(mtx);

    auto queue_ptr = std::make_unique<Queue<GameStatusDTO>>(CLIENT_QUEUE_SIZE);
    Queue<GameStatusDTO>& queue_ref = *queue_ptr;

    client_queues[client_id] = std::move(queue_ptr);

    return queue_ref;
}

void GameMonitor::unregister_client(const uint32_t client_id) {

    std::lock_guard lock(mtx);

    const auto it = client_queues.find(client_id);

    if (it != client_queues.end()) {

        try {

            it->second->close();
        } catch (const ClosedQueue&) {}
    }
}

void GameMonitor::broadcast(const GameStatusDTO& game_status_dto) {

    std::lock_guard lock(mtx);

    for (auto& [client_id, client_queue]: client_queues) {

        try {

            client_queue->try_push(game_status_dto);
        } catch (const ClosedQueue&) {}
    }
}

void GameMonitor::remove_client(const uint32_t client_id) {

    std::lock_guard lock(mtx);

    const auto it = client_queues.find(client_id);

    if (it != client_queues.end())
        client_queues.erase(it);
}


void GameMonitor::register_command_queue(Queue<GameCommand>& cmd_queue) {

    command_queue = std::ref(cmd_queue);
}

void GameMonitor::add_command(const GameCommand& command) const {

    if (command_queue.has_value()) {

        try {

            command_queue->get().push(command);
        } catch (const ClosedQueue&) {}
    }
}


GameMonitor::~GameMonitor() {

    try {

        client_queues.clear();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(GAME_MONITOR, EXCEPTION_IN_DESTRUCTOR, e.what());
    }
}
