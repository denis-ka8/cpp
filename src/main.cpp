#include <iostream>
#include "FileManager.h"

int main() {
	std::cout << "/*" << std::endl;
	std::cout << " * File Manager started!" << std::endl;
	std::cout << " * Type 'help' to show command list." << std::endl;
	std::cout << " */" << std::endl;

	FileManager fm;
	std::string command;

	while (true) {
		std::cout << fm.getCurrentPath() << "> ";
		std::getline(std::cin, command);

		if (command == "exit") {
			break;
		}

		fm.executeCommand(command);
	}

	return 0;
}