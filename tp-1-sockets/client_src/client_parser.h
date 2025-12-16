#ifndef CLIENT_PARSER_H
#define CLIENT_PARSER_H


#include <fstream>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>


struct ClientCommand {


    std::string_view command;
    std::string parameter;

    explicit ClientCommand(const std::string_view& cmd = "", const std::string& param = ""):
            command(cmd), parameter(param) {}
};


class ClientParser {


    std::string filename;
    std::vector<ClientCommand> commands;
    std::unordered_map<std::string, std::function<bool(std::istringstream&)>> command_handlers;

    bool validate_parameters(std::istringstream& stream, std::string& parameter,
                             const std::string_view& command_attempt);
    bool validate_extra_parameters(std::istringstream& stream,
                                   const std::string_view& command_attempt);
    bool validate_first_command() const;

    bool parse_command_without_parameters(std::istringstream& stream,
                                          const std::string_view& command);
    bool parse_command_with_parameters(std::istringstream& stream, const std::string_view& command);

    bool parse_username_command(std::istringstream& stream);
    bool parse_get_current_car_command(std::istringstream& stream);
    bool parse_get_market_command(std::istringstream& stream);
    bool parse_buy_car_command(std::istringstream& stream);

    std::ifstream open_file() const;
    bool process_line(const std::string& command_line);


public:
    ClientParser(const ClientParser& other) = delete;
    ClientParser& operator=(const ClientParser& other) = delete;

    explicit ClientParser(const std::string& filename);

    const std::vector<ClientCommand>& get_commands() const;

    bool parse_config();
};


#endif
