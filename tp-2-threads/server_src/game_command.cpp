#include "game_command.h"


GameCommand::GameCommand(): client_id(0), client_request(ClientRequest::NO_REQUEST) {}

GameCommand::GameCommand(const uint32_t client_id, const ClientRequest& client_request):
        client_id(client_id), client_request(client_request) {}


uint32_t GameCommand::get_client_id() const { return client_id; }

ClientRequest GameCommand::get_client_request() const { return client_request; }
