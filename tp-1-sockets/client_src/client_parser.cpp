#include "client_parser.h"

#include <sstream>

#include "../common_src/console_logger.h"
#include "../common_src/constants.h"


ClientParser::ClientParser(const std::string& filename): filename(filename) {

    command_handlers[std::string(CLIENT_COMMAND_USERNAME)] = [&](std::istringstream& stream) {
        return parse_username_command(stream);
    };
    command_handlers[std::string(CLIENT_COMMAND_GET_CURRENT_CAR)] =
            [&](std::istringstream& stream) { return parse_get_current_car_command(stream); };
    command_handlers[std::string(CLIENT_COMMAND_GET_MARKET)] = [&](std::istringstream& stream) {
        return parse_get_market_command(stream);
    };
    command_handlers[std::string(CLIENT_COMMAND_BUY_CAR)] = [&](std::istringstream& stream) {
        return parse_buy_car_command(stream);
    };
}


bool ClientParser::validate_parameters(std::istringstream& stream, std::string& parameter,
                                       const std::string_view& command_attempt) {

    if (!(stream >> parameter)) {

        ConsoleLogger console_logger;
        console_logger.log_error(command_attempt, ERROR_NO_PARAMETER);
        return false;
    }

    return true;
}

bool ClientParser::validate_extra_parameters(std::istringstream& stream,
                                             const std::string_view& command_attempt) {

    std::string extra_parameter;
    if (stream >> extra_parameter) {

        ConsoleLogger console_logger;
        console_logger.log_error(command_attempt, ERROR_EXTRA_PARAMETERS);
        return false;
    }

    return true;
}

bool ClientParser::validate_first_command() const {

    return !commands.empty() && commands[FIRST_COMMAND].command == CLIENT_COMMAND_USERNAME;
}


bool ClientParser::parse_command_without_parameters(std::istringstream& stream,
                                                    const std::string_view& command) {

    if (!validate_extra_parameters(stream, command))
        return false;

    commands.emplace_back(command, "");
    return true;
}

bool ClientParser::parse_command_with_parameters(std::istringstream& stream,
                                                 const std::string_view& command) {

    std::string parameter;
    if (!validate_parameters(stream, parameter, command))
        return false;

    if (!validate_extra_parameters(stream, command))
        return false;

    commands.emplace_back(command, parameter);
    return true;
}


bool ClientParser::parse_username_command(std::istringstream& stream) {

    if (!parse_command_with_parameters(stream, CLIENT_COMMAND_USERNAME))
        return false;

    if (!validate_first_command()) {
        ConsoleLogger console_logger;
        console_logger.log_error(CLIENT_ERROR_FIRST_COMMAND);
        return false;
    }

    return true;
}

bool ClientParser::parse_get_current_car_command(std::istringstream& stream) {

    if (!parse_command_without_parameters(stream, CLIENT_COMMAND_GET_CURRENT_CAR))
        return false;

    return true;
}

bool ClientParser::parse_get_market_command(std::istringstream& stream) {

    if (!parse_command_without_parameters(stream, CLIENT_COMMAND_GET_MARKET))
        return false;

    return true;
}

bool ClientParser::parse_buy_car_command(std::istringstream& stream) {

    if (!parse_command_with_parameters(stream, CLIENT_COMMAND_BUY_CAR))
        return false;

    return true;
}


std::ifstream ClientParser::open_file() const {

    ConsoleLogger console_logger;
    std::ifstream file(filename);
    if (!file.is_open())
        console_logger.log_error(ERROR_OPENING_FILE, filename);

    return file;
}

bool ClientParser::process_line(const std::string& command_line) {

    ConsoleLogger console_logger;
    std::istringstream stream(command_line);
    std::string command;
    stream >> command;

    auto it = command_handlers.find(command);
    if (it != command_handlers.end()) {

        return it->second(stream);
    }
    console_logger.log_error(ERROR_UNKNOWN_COMMAND, command);

    return false;
}


const std::vector<ClientCommand>& ClientParser::get_commands() const { return commands; }


bool ClientParser::parse_config() {

    std::ifstream file = open_file();
    if (!file.is_open())
        return false;

    std::string command_line;
    while (std::getline(file, command_line)) {

        if (!process_line(command_line))
            return false;
    }

    return true;
}
