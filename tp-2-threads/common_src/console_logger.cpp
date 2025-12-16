#include "console_logger.h"

#include <iostream>


void ConsoleLogger::log_error(const std::string_view& error_sender,
                              const std::string_view& first_error_message,
                              const std::string_view& second_error_message) const {

    std::cerr << '[' << error_sender << "] " << first_error_message << ' ' << second_error_message
              << '.' << std::endl;
}

void ConsoleLogger::log_error(const std::string_view& error_sender,
                              const std::string_view& error_message) const {

    std::cerr << '[' << error_sender << "] " << error_message << '.' << std::endl;
}


void ConsoleLogger::print_nitro_status(const std::string_view& nitro_status) const {

    std::cout << nitro_status << std::endl;
}
