#include "../common_src/console_logger.h"
#include "../common_src/constants.h"

#include "client.h"


int main(const int argc, const char* const argv[]) {

    ConsoleLogger console_logger;
    if (argc != CLIENT_ARGUMENTS) {

        console_logger.log_error(ERROR_ARGUMENTS_CLIENT);
        return ERROR;
    }

    const std::string hostname{argv[CLIENT_HOSTNAME]};
    const std::string port{argv[CLIENT_PORT]};
    const std::string filename{argv[CLIENT_FILENAME]};

    Client client(hostname, port, filename);
    if (!client.load_commands())
        return ERROR;

    try {

        client.start();

    } catch (const std::exception& e) {

        console_logger.log_error(e.what());
        return ERROR;
    }

    return SUCCESS;
}
