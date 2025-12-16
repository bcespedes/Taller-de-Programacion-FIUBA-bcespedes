#ifndef CONSOLE_LOGGER_H
#define CONSOLE_LOGGER_H


#include <string_view>

class ConsoleLogger {


public:
    ConsoleLogger(const ConsoleLogger& other) = delete;
    ConsoleLogger& operator=(const ConsoleLogger& other) = delete;

    ConsoleLogger() = default;

    void log_error(const std::string_view& error_sender,
                   const std::string_view& first_error_message,
                   const std::string_view& second_error_message) const;
    void log_error(const std::string_view& error_sender,
                   const std::string_view& error_message) const;

    void print_nitro_status(const std::string_view& nitro_status) const;
};


#endif
