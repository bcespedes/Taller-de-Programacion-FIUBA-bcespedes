#ifndef SERVER_PARSER_H
#define SERVER_PARSER_H


#include <fstream>
#include <functional>
#include <string>
#include <unordered_map>

#include "car_market.h"
#include "player.h"


class ServerParser {


    std::string filename;
    std::unordered_map<std::string, std::function<bool(std::istringstream&, Player&, CarMarket&)>>
            command_handlers;

    static bool validate_extra_parameters(std::istringstream& stream,
                                          const std::string_view& command_attempt);

    bool parse_money_command(std::istringstream& stream, Player& player);
    bool parse_car_command(std::istringstream& stream, CarMarket& market);

    std::ifstream open_file() const;
    bool process_line(const std::string& command_line, Player& player, CarMarket& market);


public:
    ServerParser(const ServerParser&) = delete;
    ServerParser& operator=(const ServerParser&) = delete;

    explicit ServerParser(const std::string& filename);

    bool parse_config(Player& player, CarMarket& market);
};


#endif
