#include "../common_src/console_logger.h"
#include "../common_src/constants.h"

#include "client.h"


int main(const int argc, const char* const argv[]) {

    if (argc != CLIENT_ARGUMENTS) {

        ConsoleLogger().log_error(CLIENT_MAIN, ERROR_ARGUMENTS_CLIENT);
        return ERROR;
    }

    const std::string hostname = argv[CLIENT_HOSTNAME];
    const std::string port = argv[CLIENT_PORT];

    try {

        Client client(hostname, port);
        client.run();
    } catch (const std::exception& e) {

        ConsoleLogger().log_error(CLIENT_MAIN, e.what());
        return ERROR;
    } catch (...) {

        ConsoleLogger().log_error(CLIENT_MAIN, UNKNOWN_EXCEPTION);
        return ERROR;
    }

    return SUCCESS;
}
