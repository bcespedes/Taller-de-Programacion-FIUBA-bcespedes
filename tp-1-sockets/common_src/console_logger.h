#ifndef CONSOLE_LOGGER_H
#define CONSOLE_LOGGER_H


#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>


class ConsoleLogger {


    std::string format_price(uint32_t price);
    std::string format_car(const std::string& car_name, uint16_t year, uint32_t price);


public:
    ConsoleLogger(const ConsoleLogger& other) = delete;
    ConsoleLogger& operator=(const ConsoleLogger& other) = delete;

    ConsoleLogger() = default;

    void log_error(const std::string_view& error_message);
    void log_error(const std::string_view& first_error_message,
                   const std::string_view& second_error_message);

    void print_client_initial_balance(uint32_t balance);
    void print_client_current_car(const std::string& car_name, uint16_t year, uint32_t price);
    void print_client_market_info(const std::string& car_name, uint16_t year, uint32_t price);
    void print_client_car_bought(const std::string& car_name, uint16_t year, uint32_t price,
                                 uint32_t remaining_money);

    void print_server_started();
    void print_server_welcome(const std::string& username, uint32_t balance);
    void print_server_car_sent(const std::string& car_name, uint16_t year, uint32_t price);
    void print_server_market_sent(size_t market_size);
    void print_server_car_bought(const std::string& car_name, uint32_t remaining_money);
};


#endif
