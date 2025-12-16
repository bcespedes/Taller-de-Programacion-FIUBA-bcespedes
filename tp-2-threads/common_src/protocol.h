#ifndef PROTOCOL_H
#define PROTOCOL_H


#include <vector>

#include <arpa/inet.h>

#include "constants.h"
#include "socket.h"


class Protocol {


protected:
    Socket& socket;
    std::vector<uint8_t> protocol_buffer;

    void add_uint8_to_buffer(uint8_t value);
    void add_uint16_to_buffer(uint16_t value);
    void send_buffer();

    uint8_t recv_uint8() const;
    uint16_t recv_uint16();

    uint8_t recv_message() const;


public:
    Protocol(const Protocol& other) = delete;
    Protocol& operator=(const Protocol& other) = delete;

    explicit Protocol(Socket& socket);
    void stop();

    virtual ~Protocol() = default;
};


#endif
