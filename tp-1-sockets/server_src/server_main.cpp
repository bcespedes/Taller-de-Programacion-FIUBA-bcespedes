#include "../common_src/console_logger.h"
#include "../common_src/constants.h"

#include "server.h"


int main(const int argc, const char* const argv[]) {

    ConsoleLogger console_logger;
    if (argc != SERVER_ARGUMENTS) {

        console_logger.log_error(ERROR_ARGUMENTS_SERVER);
        return ERROR;
    }

    const std::string port{argv[SERVER_PORT]};
    const std::string filename{argv[SERVER_FILENAME]};

    Server server(port, filename);
    if (!server.load_commands())
        return ERROR;

    try {

        server.start();

    } catch (const std::exception& e) {

        console_logger.log_error(e.what());
        return ERROR;
    }

    return SUCCESS;
}
