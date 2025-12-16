#ifndef CONSTANTS_H
#define CONSTANTS_H


#include <cstdint>
#include <string_view>


// ===== MAIN =====

constexpr uint8_t CLIENT_ARGUMENTS = 4;
constexpr uint8_t CLIENT_HOSTNAME = 1;
constexpr uint8_t CLIENT_PORT = 2;
constexpr uint8_t CLIENT_FILENAME = 3;
constexpr std::string_view ERROR_ARGUMENTS_CLIENT =
        "3 arguments are needed: <hostname> <port> and <file>.";

constexpr uint8_t SERVER_ARGUMENTS = 3;
constexpr uint8_t SERVER_PORT = 1;
constexpr uint8_t SERVER_FILENAME = 2;
constexpr std::string_view ERROR_ARGUMENTS_SERVER = "2 arguments are needed: <port> and <file>.";

constexpr uint8_t SUCCESS = 0;
constexpr uint8_t ERROR = 1;


// ===== PROTOCOL =====

constexpr uint8_t NO_REQUEST = 0x00;
constexpr uint8_t SEND_USERNAME = 0x01;
constexpr uint8_t SEND_INITIAL_BALANCE = 0x02;
constexpr uint8_t GET_CURRENT_CAR = 0x03;
constexpr uint8_t SEND_CURRENT_CAR = 0x04;
constexpr uint8_t GET_MARKET_INFO = 0x05;
constexpr uint8_t SEND_MARKET_INFO = 0x06;
constexpr uint8_t BUY_CAR = 0x07;
constexpr uint8_t SEND_CAR_BOUGHT = 0x08;
constexpr uint8_t SEND_ERROR_MESSAGE = 0x09;
constexpr uint8_t CONVERSION_FACTOR = 100;
constexpr std::string_view ERROR_NO_CAR_BOUGHT = "No car bought";
constexpr std::string_view ERROR_INSUFFICIENT_FUNDS = "Insufficient funds";
constexpr std::string_view ERROR_CAR_NOT_FOUND = "Car not found";
constexpr std::string_view ERROR_INVALID_PROTOCOL = "Invalid protocol.";


// ===== GENERAL =====

constexpr std::string_view INITIAL_BALANCE = "Initial balance: ";
constexpr std::string_view ERROR_MESSAGE = "Error: ";
constexpr std::string_view ERROR_OPENING_FILE = "Error opening file: ";
constexpr std::string_view ERROR_UNKNOWN_COMMAND = "Unknown command: ";
constexpr std::string_view ERROR_EXTRA_PARAMETERS = " command received with extra parameters.";
constexpr std::string_view ERROR_NO_PARAMETER = " command received without a parameter.";
constexpr std::string_view ERROR_INSUFFICIENT_INCONSISTENT_PARAMETERS =
        " command received with insufficient or inconsistent parameters.";


// ===== CLIENT =====

constexpr uint8_t FIRST_COMMAND = 0;
constexpr std::string_view CLIENT_COMMAND_USERNAME = "username";
constexpr std::string_view CLIENT_COMMAND_GET_CURRENT_CAR = "get_current_car";
constexpr std::string_view CLIENT_COMMAND_GET_MARKET = "get_market";
constexpr std::string_view CLIENT_COMMAND_BUY_CAR = "buy_car";

constexpr std::string_view CLIENT_CURRENT_CAR = "Current car: ";
constexpr std::string_view CLIENT_CAR_YEAR = ", year: ";
constexpr std::string_view CLIENT_CAR_PRICE = ", price: ";
constexpr std::string_view CLIENT_CAR_BOUGHT = "Car bought: ";
constexpr std::string_view CLIENT_REMAINING_BALANCE = "Remaining balance: ";
constexpr std::string_view CLIENT_ERROR_FIRST_COMMAND = "first command must be username <name>.";


// ===== SERVER =====

constexpr std::string_view SERVER_COMMAND_MONEY = "money";
constexpr std::string_view SERVER_COMMAND_CAR = "car";

constexpr std::string_view SERVER_STARTED = "Server started";
constexpr std::string_view SERVER_WELCOME = "Hello, ";
constexpr std::string_view SERVER_CAR = "Car ";
constexpr std::string_view SERVER_BLANK = " ";
constexpr std::string_view SERVER_SENT = " sent";
constexpr std::string_view SERVER_CARS_SENT = " cars sent";
constexpr std::string_view SERVER_NEW_CAR = "New cars name: ";
constexpr std::string_view SERVER_REMAINING_BALANCE = " --- remaining balance: ";


#endif
