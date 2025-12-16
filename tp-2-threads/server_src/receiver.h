#ifndef RECEIVER_H
#define RECEIVER_H


#include <functional>
#include <unordered_map>

#include "../common_src/thread.h"

#include "game_monitor.h"
#include "server_protocol.h"


class Receiver final: public Thread {


    ServerProtocol& server_protocol;
    GameMonitor& game_monitor;
    uint32_t client_id;
    std::unordered_map<ClientRequest, std::function<void()>> request_handlers;


public:
    Receiver(const Receiver&) = delete;
    Receiver& operator=(const Receiver&) = delete;

    explicit Receiver(ServerProtocol& server_protocol, GameMonitor& game_monitor,
                      uint32_t client_id);

    void run() override;
    void stop() override;

    ~Receiver() override;
};


#endif
