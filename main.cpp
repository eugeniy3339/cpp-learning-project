#include "scripts/commands.h"
#include "scripts/data.h"

namespace Database {
	DataContainer* DataContainer::instance = nullptr;
}

int main() {
	Database::DataContainer dataContainer{};
	Database::CommandsListener commandListener{};

	return 0;
}