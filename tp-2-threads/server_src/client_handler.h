#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H


#include "../common_src/protocol.h"

#include "receiver.h"
#include "sender.h"


class ClientHandler {


    Socket client_socket;
    ServerProtocol server_protocol;
    GameMonitor& game_monitor;
    uint32_t client_id;

    Sender sender;
    Receiver receiver;

    void stop();


public:
    ClientHandler(const ClientHandler&) = delete;
    ClientHandler& operator=(const ClientHandler&) = delete;

    explicit ClientHandler(Socket&& socket, GameMonitor& game_monitor);

    bool is_alive() const;

    ~ClientHandler();
};


#endif
