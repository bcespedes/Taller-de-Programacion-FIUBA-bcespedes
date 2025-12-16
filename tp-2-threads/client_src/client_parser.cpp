#include "client_parser.h"

#include "../common_src/console_logger.h"
#include "../common_src/constants.h"


ClientParser::ClientParser(): current_parameter(0) {

    command_handlers[std::string(CLIENT_CMD_NITRO)] = [&](std::istringstream& stream) {
        return parse_nitro_command(stream);
    };
    command_handlers[std::string(CLIENT_CMD_READ)] = [&](std::istringstream& stream) {
        return parse_read_command(stream);
    };
    command_handlers[std::string(CLIENT_CMD_EXIT)] = [&](std::istringstream& stream) {
        return parse_exit_command(stream);
    };
}


bool ClientParser::validate_extra_parameters(std::istringstream& stream,
                                             const std::string_view& command) {

    if (std::string extra; stream >> extra) {

        ConsoleLogger().log_error(CLIENT_PARSER, command, ERROR_EXTRA_PARAMETERS);
        return false;
    }

    return true;
}

bool ClientParser::validate_numeric_parameter(std::istringstream& stream, int& parameter,
                                              const std::string_view& command) {

    if (!(stream >> parameter) || parameter <= 0) {

        ConsoleLogger().log_error(CLIENT_PARSER, command, ERROR_INVALID_INSUFFICIENT_PARAMETERS);
        return false;
    }

    return true;
}


bool ClientParser::parse_nitro_command(std::istringstream& stream) {

    return validate_extra_parameters(stream, CLIENT_CMD_NITRO);
}

bool ClientParser::parse_read_command(std::istringstream& stream) {

    return validate_numeric_parameter(stream, current_parameter, CLIENT_CMD_READ) &&
           validate_extra_parameters(stream, CLIENT_CMD_READ);
}

bool ClientParser::parse_exit_command(std::istringstream& stream) {

    return validate_extra_parameters(stream, CLIENT_CMD_EXIT);
}


bool ClientParser::parse_command_line(const std::string& command_line) {

    std::istringstream stream(command_line);
    std::string command;
    stream >> command;

    const auto it = command_handlers.find(command);

    if (it != command_handlers.end()) {

        current_command = command;
        return it->second(stream);
    }
    ConsoleLogger().log_error(CLIENT_PARSER, ERROR_UNKNOWN_COMMAND, command);

    return false;
}


std::string_view ClientParser::get_command() const { return current_command; }

int ClientParser::get_parameter() const { return current_parameter; }
