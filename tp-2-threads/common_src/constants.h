#ifndef CONSTANTS_H
#define CONSTANTS_H


#include <cstdint>
#include <string_view>


// ===== MAIN =====

constexpr std::string_view CLIENT_MAIN = "CLIENT MAIN";
constexpr uint8_t CLIENT_ARGUMENTS = 3;
constexpr uint8_t CLIENT_HOSTNAME = 1;
constexpr uint8_t CLIENT_PORT = 2;
constexpr std::string_view ERROR_ARGUMENTS_CLIENT =
        "2 arguments are needed: <hostname or IP> <service_name or port>";


constexpr std::string_view SERVER_MAIN = "SERVER MAIN";
constexpr uint8_t SERVER_ARGUMENTS = 2;
constexpr uint8_t SERVER_PORT = 1;
constexpr std::string_view ERROR_ARGUMENTS_SERVER = "1 argument is needed: <service_name or port>";

constexpr std::string_view ERROR_INVALID_PROTOCOL = "Invalid protocol";
constexpr std::string_view UNKNOWN_EXCEPTION = "Unknown exception";
constexpr uint8_t SUCCESS = 0;
constexpr uint8_t ERROR = 1;


// ===== CLIENT =====

constexpr std::string_view CLIENT_CMD_NITRO = "nitro";
constexpr std::string_view CLIENT_CMD_READ = "read";
constexpr std::string_view CLIENT_CMD_EXIT = "exit";

constexpr std::string_view CLIENT = "CLIENT";
constexpr std::string_view ERROR_INVALID_COMMAND = "Invalid command";
constexpr std::string_view ERROR_SERVER_DISCONNECTED = "Server disconnected";

constexpr std::string_view CLIENT_PARSER = "CLIENT PARSER";
constexpr std::string_view ERROR_EXTRA_PARAMETERS = "command received with extra parameters";
constexpr std::string_view ERROR_INVALID_INSUFFICIENT_PARAMETERS =
        "command received with invalid or insufficient parameters";
constexpr std::string_view ERROR_UNKNOWN_COMMAND = "Unknown command:";


// ===== SERVER =====

constexpr char SERVER_CMD_EXIT = 'q';
constexpr unsigned int GAME_LOOP_QUEUE_SIZE = 1000;
constexpr unsigned int CLIENT_QUEUE_SIZE = 100;

constexpr std::string_view EXCEPTION = "Exception:";
constexpr std::string_view EXCEPTION_IN_DESTRUCTOR = "Exception in destructor:";

constexpr std::string_view SERVER = "SERVER";
constexpr std::string_view ACCEPTOR = "ACCEPTOR";
constexpr std::string_view CLIENT_HANDLER = "CLIENT HANDLER";
constexpr std::string_view SENDER = "SENDER";
constexpr std::string_view RECEIVER = "RECEIVER";
constexpr std::string_view GAME_LOOP = "GAME LOOP";
constexpr std::string_view GAME_MONITOR = "GAME MONITOR";


// ===== PROTOCOL =====

constexpr uint8_t NO_RESPONSE = 0x00;
constexpr uint8_t NITRO_ACTIVATE = 0x04;

constexpr uint8_t NO_REQUEST = 0x00;
constexpr uint8_t GAME_UPDATE = 0x10;
constexpr uint8_t NITRO_ACTIVATED = 0x07;
constexpr uint8_t NITRO_EXPIRED = 0x08;
constexpr std::string_view CAR_HIT_NITRO = "A car hit the nitro!";
constexpr std::string_view CAR_OUT_OF_JUICE = "A car is out of juice.";


// ===== GAME LOOP =====

constexpr uint8_t SLEEP_MS = 250;
constexpr uint8_t NITRO_DURATION = 12;


#endif
