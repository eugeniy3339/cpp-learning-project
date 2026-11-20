#include "scripts/commands.h"
#include "scripts/data.h"

int main() {
	Database::Container container{};
	Database::CommandsListener commandsListener(container);

	return 0;
}