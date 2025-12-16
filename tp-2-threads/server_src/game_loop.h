#ifndef GAME_LOOP_H
#define GAME_LOOP_H


#include <functional>
#include <unordered_map>

#include "../common_src/thread.h"

#include "car.h"
#include "game_monitor.h"


class GameLoop final: public Thread {


    Queue<GameCommand> command_queue;
    GameMonitor& game_monitor;
    std::unordered_map<uint32_t, Car> cars;
    std::unordered_map<ClientRequest, std::function<void(const GameCommand&)>> command_handlers;

    uint8_t count_active_nitros() const;
    void remove_car(uint32_t client_id);

    void process_commands();
    void handle_nitro_activation(const GameCommand& game_command);
    void handle_disconnection(const GameCommand& game_command);
    void handle_command(const GameCommand& game_command);
    void update_nitros();


public:
    GameLoop(const GameLoop&) = delete;
    GameLoop& operator=(const GameLoop&) = delete;

    explicit GameLoop(GameMonitor& game_monitor);

    void run() override;
    void stop() override;

    ~GameLoop() override;
};


#endif
