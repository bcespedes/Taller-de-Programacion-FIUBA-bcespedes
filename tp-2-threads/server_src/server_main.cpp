#include "../common_src/console_logger.h"
#include "../common_src/constants.h"

#include "server.h"


int main(const int argc, const char* const argv[]) {

    if (argc != SERVER_ARGUMENTS) {

        ConsoleLogger().log_error(SERVER_MAIN, ERROR_ARGUMENTS_SERVER);
        return ERROR;
    }

    const std::string port = argv[SERVER_PORT];

    try {

        Server server(port);
        server.run();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(SERVER_MAIN, e.what());
        return ERROR;
    } catch (...) {

        ConsoleLogger().log_error(SERVER_MAIN, UNKNOWN_EXCEPTION);
        return ERROR;
    }

    return SUCCESS;
}
