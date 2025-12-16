#include "client.h"

#include "../common_src/console_logger.h"


Client::Client(const std::string& hostname, const std::string& port, const std::string& filename):
        client_protocol(hostname, port), client_parser(filename) {}


void Client::execute_command(const ClientCommand& client_command) {

    if (client_command.command == CLIENT_COMMAND_USERNAME)
        request_send_initial_balance(client_command.parameter);

    else if (client_command.command == CLIENT_COMMAND_GET_CURRENT_CAR)
        request_get_current_car();

    else if (client_command.command == CLIENT_COMMAND_GET_MARKET)
        request_get_market_info();

    else if (client_command.command == CLIENT_COMMAND_BUY_CAR)
        request_buy_car(client_command.parameter);
}

void Client::run_client_loop() {

    const auto& commands = client_parser.get_commands();
    for (const auto& client_command: commands) execute_command(client_command);
}


void Client::request_send_initial_balance(const std::string& username) {

    const PlayerDTO player_dto(username);
    client_protocol.send_username(player_dto);

    const PlayerDTO& response_player_dto = client_protocol.recv_initial_balance();
    ConsoleLogger console_logger;
    console_logger.print_client_initial_balance(response_player_dto.balance);
}

void Client::request_get_current_car() {

    client_protocol.send_current_car();
    ConsoleLogger console_logger;

    ServerResponse server_response = client_protocol.receive_server_response();
    if (server_response == ServerResponse::GET_CURRENT_CAR) {

        const CarDTO& car_dto = client_protocol.recv_current_car();
        console_logger.print_client_current_car(car_dto.name, car_dto.year, car_dto.price);

    } else if (server_response == ServerResponse::SEND_ERROR_MESSAGE) {

        request_send_error_message();
    } else if (server_response == ServerResponse::UNKNOWN) {

        console_logger.log_error(ERROR_INVALID_PROTOCOL);
    }
}

void Client::request_get_market_info() {

    client_protocol.send_get_market_info();
    ConsoleLogger console_logger;

    ServerResponse server_response = client_protocol.receive_server_response();
    if (server_response == ServerResponse::SEND_MARKET_INFO) {

        const MarketDTO& market_dto = client_protocol.recv_market_info();
        for (const auto& car_dto: market_dto.cars)
            console_logger.print_client_market_info(car_dto.name, car_dto.year, car_dto.price);

    } else if (server_response == ServerResponse::SEND_ERROR_MESSAGE) {

        request_send_error_message();
    } else if (server_response == ServerResponse::UNKNOWN) {

        console_logger.log_error(ERROR_INVALID_PROTOCOL);
    }
}

void Client::request_buy_car(const std::string& car_name) {

    const CarDTO wanted_car_dto(car_name);
    client_protocol.send_buy_car(wanted_car_dto);
    ConsoleLogger console_logger;

    ServerResponse server_response = client_protocol.receive_server_response();
    if (server_response == ServerResponse::SEND_CAR_BOUGHT) {

        const BoughtCarDTO& bought_car_dto = client_protocol.recv_car_bought();
        const CarDTO& car_dto = bought_car_dto.car;
        console_logger.print_client_car_bought(car_dto.name, car_dto.year, car_dto.price,
                                               bought_car_dto.remaining_money);

    } else if (server_response == ServerResponse::SEND_ERROR_MESSAGE) {

        request_send_error_message();
    } else if (server_response == ServerResponse::UNKNOWN) {

        console_logger.log_error(ERROR_INVALID_PROTOCOL);
    }
}

void Client::request_send_error_message() {

    const ErrorDTO& error_dto = client_protocol.recv_error_message();
    ConsoleLogger console_logger;
    console_logger.log_error(error_dto.message);
}


bool Client::load_commands() { return client_parser.parse_config(); }

void Client::start() { run_client_loop(); }
