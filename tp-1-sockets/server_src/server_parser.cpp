#include "server_parser.h"

#include <sstream>

#include "../common_src/console_logger.h"
#include "../common_src/constants.h"


ServerParser::ServerParser(const std::string& filename): filename(filename) {

    command_handlers[std::string(SERVER_COMMAND_MONEY)] = [&](std::istringstream& stream,
                                                              Player& player, CarMarket&) {
        return parse_money_command(stream, player);
    };
    command_handlers[std::string(SERVER_COMMAND_CAR)] = [&](std::istringstream& stream, Player&,
                                                            CarMarket& market) {
        return parse_car_command(stream, market);
    };
}


bool ServerParser::validate_extra_parameters(std::istringstream& stream,
                                             const std::string_view& command_attempt) {

    std::string extra_parameter;
    if (stream >> extra_parameter) {

        ConsoleLogger console_logger;
        console_logger.log_error(command_attempt, ERROR_EXTRA_PARAMETERS);
        return false;
    }

    return true;
}


bool ServerParser::parse_money_command(std::istringstream& stream, Player& player) {

    uint32_t initial_balance;
    if (!(stream >> initial_balance)) {

        ConsoleLogger console_logger;
        console_logger.log_error(SERVER_COMMAND_MONEY, ERROR_NO_PARAMETER);
        return false;
    }

    if (!validate_extra_parameters(stream, SERVER_COMMAND_MONEY))
        return false;

    player.set_initial_balance(initial_balance);
    return true;
}

bool ServerParser::parse_car_command(std::istringstream& stream, CarMarket& market) {

    std::string name;
    uint16_t year;
    uint32_t price;

    if (!(stream >> name >> year >> price)) {

        ConsoleLogger console_logger;
        console_logger.log_error(SERVER_COMMAND_CAR, ERROR_INSUFFICIENT_INCONSISTENT_PARAMETERS);
        return false;
    }

    if (!validate_extra_parameters(stream, SERVER_COMMAND_CAR))
        return false;

    market.add_car(name, year, price);
    return true;
}


std::ifstream ServerParser::open_file() const {

    ConsoleLogger console_logger;
    std::ifstream file(filename);
    if (!file.is_open())
        console_logger.log_error(ERROR_OPENING_FILE, filename);

    return file;
}

bool ServerParser::process_line(const std::string& command_line, Player& player,
                                CarMarket& market) {

    ConsoleLogger console_logger;
    std::istringstream stream(command_line);
    std::string command;
    stream >> command;

    auto it = command_handlers.find(command);
    if (it != command_handlers.end()) {

        return it->second(stream, player, market);
    }
    console_logger.log_error(ERROR_UNKNOWN_COMMAND, command);

    return false;
}


bool ServerParser::parse_config(Player& player, CarMarket& market) {

    std::ifstream file = open_file();
    if (!file.is_open())
        return false;

    std::string command_line;
    while (std::getline(file, command_line)) {

        if (!process_line(command_line, player, market))
            return false;
    }

    return true;
}
