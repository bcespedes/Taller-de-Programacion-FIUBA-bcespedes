#include "console_logger.h"

#include "constants.h"


std::string ConsoleLogger::format_price(const uint32_t price) {

    std::ostringstream stream;
    stream << std::fixed << std::setprecision(2) << (price / 1.0);

    return stream.str();
}

std::string ConsoleLogger::format_car(const std::string& car_name, const uint16_t year,
                                      const uint32_t price) {

    return car_name + std::string(SERVER_BLANK) + std::to_string(year) + std::string(SERVER_BLANK) +
           format_price(price);
}


void ConsoleLogger::log_error(const std::string_view& error_message) {

    std::cout << ERROR_MESSAGE << error_message << std::endl;
}

void ConsoleLogger::log_error(const std::string_view& first_error_message,
                              const std::string_view& second_error_message) {

    std::cout << ERROR_MESSAGE << first_error_message << second_error_message << std::endl;
}


void ConsoleLogger::print_client_initial_balance(const uint32_t balance) {

    std::cout << INITIAL_BALANCE << balance << std::endl;
}

void ConsoleLogger::print_client_current_car(const std::string& car_name, const uint16_t year,
                                             const uint32_t price) {

    std::cout << CLIENT_CURRENT_CAR << car_name << CLIENT_CAR_YEAR << year << CLIENT_CAR_PRICE
              << format_price(price) << std::endl;
}

void ConsoleLogger::print_client_market_info(const std::string& car_name, const uint16_t year,
                                             const uint32_t price) {

    std::cout << car_name << CLIENT_CAR_YEAR << year << CLIENT_CAR_PRICE << format_price(price)
              << std::endl;
}

void ConsoleLogger::print_client_car_bought(const std::string& car_name, const uint16_t year,
                                            const uint32_t price, const uint32_t remaining_money) {

    std::cout << CLIENT_CAR_BOUGHT << car_name << CLIENT_CAR_YEAR << year << CLIENT_CAR_PRICE
              << format_price(price) << std::endl;
    std::cout << CLIENT_REMAINING_BALANCE << remaining_money << std::endl;
}


void ConsoleLogger::print_server_started() { std::cout << SERVER_STARTED << std::endl; }

void ConsoleLogger::print_server_welcome(const std::string& username, const uint32_t balance) {

    std::cout << SERVER_WELCOME << username << std::endl;
    std::cout << INITIAL_BALANCE << balance << std::endl;
}

void ConsoleLogger::print_server_car_sent(const std::string& car_name, const uint16_t year,
                                          const uint32_t price) {

    std::cout << SERVER_CAR << car_name << SERVER_BLANK << price << SERVER_BLANK << year
              << SERVER_SENT << std::endl;
}

void ConsoleLogger::print_server_market_sent(const size_t market_size) {
    std::cout << market_size << SERVER_CARS_SENT << std::endl;
}

void ConsoleLogger::print_server_car_bought(const std::string& car_name,
                                            const uint32_t remaining_money) {

    std::cout << SERVER_NEW_CAR << car_name << SERVER_REMAINING_BALANCE << remaining_money
              << std::endl;
}
