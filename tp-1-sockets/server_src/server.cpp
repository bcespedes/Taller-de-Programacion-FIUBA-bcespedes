#include "server.h"

#include "../common_src/console_logger.h"


Server::Server(const std::string& port, const std::string& filename):
        server_protocol(port), server_parser(filename) {}


void Server::execute_command(const ClientRequest client_request) {

    switch (client_request) {

        case ClientRequest::NO_REQUEST:
            break;
        case ClientRequest::SEND_USERNAME:
            answer_send_initial_balance_request();
            break;
        case ClientRequest::SEND_CURRENT_CAR:
            answer_get_current_car_request();
            break;
        case ClientRequest::GET_MARKET_INFO:
            answer_get_market_info_request();
            break;
        case ClientRequest::BUY_CAR:
            answer_buy_car_request();
            break;
        case ClientRequest::UNKNOWN:
            ConsoleLogger console_logger;
            console_logger.log_error(ERROR_INVALID_PROTOCOL);
            break;
    }
}

void Server::run_server_loop() {

    while (!server_protocol.is_client_disconnected()) {
        const ClientRequest client_request = server_protocol.receive_next_request();
        execute_command(client_request);
    }
}


void Server::answer_send_initial_balance_request() {

    const PlayerDTO& player_dto = server_protocol.recv_username();
    player.set_username(player_dto.username);

    const PlayerDTO response_player_dto(player.get_username(), player.get_current_balance());
    server_protocol.send_initial_balance(response_player_dto);
    ConsoleLogger console_logger;
    console_logger.print_server_welcome(response_player_dto.username, response_player_dto.balance);
}

void Server::answer_get_current_car_request() {

    if (player.has_car()) {
        const CarDTO& car_dto = player.create_car_dto();
        server_protocol.send_current_car(car_dto);
        ConsoleLogger console_logger;
        console_logger.print_server_car_sent(car_dto.name, car_dto.year, car_dto.price);

    } else {

        answer_send_error_message_request(ERROR_NO_CAR_BOUGHT);
    }
}

void Server::answer_get_market_info_request() {

    const MarketDTO& market_dto = market.create_dto();
    server_protocol.send_market_info(market_dto);
    ConsoleLogger console_logger;
    console_logger.print_server_market_sent(market_dto.size);
}

void Server::answer_buy_car_request() {

    const CarDTO& wanted_car_dto = server_protocol.recv_buy_car();
    const auto found_car = market.find_car(wanted_car_dto.name);

    if (!found_car.has_value()) {

        answer_send_error_message_request(ERROR_CAR_NOT_FOUND);
    } else if (!player.can_afford(found_car->get().get_price())) {

        answer_send_error_message_request(ERROR_INSUFFICIENT_FUNDS);
    } else if (player.buy_car(found_car->get())) {

        const Car& car = found_car->get();
        const BoughtCarDTO& bought_car_dto = player.create_bought_car_dto(car);
        server_protocol.send_car_bought(bought_car_dto);
        const CarDTO& car_dto = bought_car_dto.car;
        ConsoleLogger console_logger;
        console_logger.print_server_car_bought(car_dto.name, bought_car_dto.remaining_money);
    }
}

void Server::answer_send_error_message_request(const std::string_view& error_description) {

    const ErrorDTO error_dto(std::string{error_description});
    server_protocol.send_error_message(error_dto);
    ConsoleLogger console_logger;
    console_logger.log_error(error_dto.message);
}


bool Server::load_commands() { return server_parser.parse_config(player, market); }

void Server::start() {

    ConsoleLogger console_logger;
    console_logger.print_server_started();
    this->server_protocol.accept_client();
    run_server_loop();
}
