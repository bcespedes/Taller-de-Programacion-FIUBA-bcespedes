#ifndef SENDER_H
#define SENDER_H


#include "../common_src/thread.h"

#include "game_monitor.h"
#include "server_protocol.h"


class Sender final: public Thread {


    ServerProtocol& server_protocol;
    GameMonitor& game_monitor;
    uint32_t client_id;
    Queue<GameStatusDTO>& client_message_queue;


public:
    Sender(const Sender&) = delete;
    Sender& operator=(const Sender&) = delete;

    explicit Sender(ServerProtocol& server_protocol, GameMonitor& game_monitor, uint32_t client_id);

    void run() override;
    void stop() override;

    ~Sender() override;
};


#endif
