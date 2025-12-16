#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H


#include <memory>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <vector>

#include "../common_src/game_status_dto.h"
#include "../common_src/queue.h"

#include "game_command.h"


class GameMonitor {


    std::mutex mtx;
    std::unordered_map<uint32_t, std::unique_ptr<Queue<GameStatusDTO>>> client_queues;
    std::optional<std::reference_wrapper<Queue<GameCommand>>> command_queue;
    uint32_t next_client_id = 0;


public:
    GameMonitor(const GameMonitor&) = delete;
    GameMonitor& operator=(const GameMonitor&) = delete;

    GameMonitor() = default;

    uint32_t get_client_id();
    Queue<GameStatusDTO>& register_client(uint32_t client_id);
    void unregister_client(uint32_t client_id);
    void broadcast(const GameStatusDTO& game_status_dto);
    void remove_client(uint32_t client_id);

    void register_command_queue(Queue<GameCommand>& cmd_queue);
    void add_command(const GameCommand& command) const;

    ~GameMonitor();
};


#endif
