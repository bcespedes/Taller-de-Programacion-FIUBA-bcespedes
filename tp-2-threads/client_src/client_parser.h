#ifndef CLIENT_PARSER_H
#define CLIENT_PARSER_H


#include <functional>
#include <sstream>
#include <string>
#include <unordered_map>


class ClientParser {


    std::unordered_map<std::string, std::function<bool(std::istringstream&)>> command_handlers;

    std::string current_command;
    int current_parameter;

    bool validate_extra_parameters(std::istringstream& stream, const std::string_view& command);
    bool validate_numeric_parameter(std::istringstream& stream, int& parameter,
                                    const std::string_view& command);

    bool parse_nitro_command(std::istringstream& stream);
    bool parse_read_command(std::istringstream& stream);
    bool parse_exit_command(std::istringstream& stream);


public:
    ClientParser(const ClientParser&) = delete;
    ClientParser& operator=(const ClientParser&) = delete;

    ClientParser();

    bool parse_command_line(const std::string& command_line);

    std::string_view get_command() const;
    int get_parameter() const;
};


#endif
