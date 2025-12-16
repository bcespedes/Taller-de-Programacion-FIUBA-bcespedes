#include "protocol.h"

#include <cstring>


Protocol::Protocol(Socket& socket): socket(socket) {}


void Protocol::add_uint8_to_buffer(const uint8_t value) {

    const size_t old_size = protocol_buffer.size();
    protocol_buffer.resize(old_size + sizeof(value));

    std::memcpy(protocol_buffer.data() + old_size, &value, sizeof(value));
}

void Protocol::add_uint16_to_buffer(uint16_t value) {

    const uint16_t value_to_send = htons(value);
    const size_t old_size = protocol_buffer.size();
    protocol_buffer.resize(old_size + sizeof(value_to_send));

    std::memcpy(protocol_buffer.data() + old_size, &value_to_send, sizeof(value_to_send));
}

void Protocol::send_buffer() {

    if (!protocol_buffer.empty()) {

        socket.sendall(protocol_buffer.data(), protocol_buffer.size());
        protocol_buffer.clear();
    }
}


uint8_t Protocol::recv_uint8() const {

    uint8_t value_to_recv = 0;
    socket.recvall(&value_to_recv, sizeof(value_to_recv));

    return value_to_recv;
}

uint16_t Protocol::recv_uint16() {

    uint16_t value_to_recv = 0;
    socket.recvall(&value_to_recv, sizeof(value_to_recv));

    return ntohs(value_to_recv);
}


uint8_t Protocol::recv_message() const { return recv_uint8(); }

void Protocol::stop() {

    socket.shutdown(SHUT_RDWR);
    socket.close();
}
