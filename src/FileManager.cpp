#include "FileManager.h"
#include <iostream>
#include <filesystem>
#include <sstream>
#include <vector>
#include <unordered_set>
#include <map>
#include <string>

namespace fs = std::filesystem;

FileManager::FileManager() {
	currentPath = fs::current_path().string();
	initCommands();
}

std::string FileManager::getCurrentPath() {
	return currentPath;
}

void FileManager::executeCommand(const std::string& command) {
	std::stringstream ss(command);
	std::string cmd;
	std::string word;

	ss >> cmd;
	if (cmd.empty()) return;

	if (cmd == "help") {
		showHelp();
		return;
	}

	std::map<std::string, Command>::iterator itr = commandRegistry.find(cmd);
	if (itr == commandRegistry.end()) {
		std::cout << "Command '" << cmd << "' not found!" << std::endl;
		return;
	}

	if (!itr->second.handler) {
		std::cout << "Error: command handler is misiing!" << std::endl;
		return;
	}

	std::vector<std::string> args;
	std::string arg;
	while (ss >> arg) {
		args.push_back(arg);
	}

	try {
		itr->second.handler(*this, args);
	} catch (const std::bad_function_call&) {
		std::cout << "Error: handler not initialized!" << std::endl;
	} catch (const std::exception& e) {
		std::cout << "Command handle error:" << e.what() << std::endl;
	} catch (...) {
		std::cout << "Unexpected error" << std::endl;
	}
}

void FileManager::listFiles() {
	try {
		for (const auto& entry : fs::directory_iterator(currentPath)) {
			std::cout << entry.path().filename().string() << std::endl;
		}
	} catch (const fs::filesystem_error& e) {
		std::cout << "Error: " << e.what() << std::endl;
	}
}

void FileManager::changeDirectory(const std::string& path) {
	try {
		fs::current_path(path);
		currentPath = fs::current_path().string();
	} catch (const fs::filesystem_error& e) {
		std::cout << "Directory change error: " << e.what() << std::endl;
	}
}

void FileManager::showHelp() {
	std::cout << "Show help." << std::endl;
	for (std::map<std::string, Command>::iterator it = commandRegistry.begin(); it != commandRegistry.end(); ++it) {
		std::cout << it->second.name << "\t" << it->second.description  << std::endl;
		for (std::map<std::string, std::string>::iterator itOpt = it->second.options.begin(); itOpt != it->second.options.end(); ++itOpt) {
			std::cout << "\t" << itOpt->first << "\t" << itOpt->second << std::endl;
		}
	}
}

// Command handlers
void FileManager::handleLs(std::vector<std::string> args) {
	std::cout << "handleLs" << std::endl;
	
}

// Initialization
void FileManager::initCommands() {
	std::cout << "Initialize commands." << std::endl;
	commandRegistry["ls"] = {
		"ls",
		"List of directory files",
		{
			{"-l", "long format"},
			{"-a", "show hidden"},
			{"-la", "combination of long format with hidden"},
			{"-R", "recursive"},
			{"-t", "sort by date"}
		},
		[](FileManager& fm, const auto& args) { fm.handleLs(args); }
	};
	commandRegistry["cd"] = {
		"cd",
		"Change the directory",
		{}
	};
	commandRegistry["mkdir"] = {
		"mkdir",
		"Create one or more new directories",
		{
			{"-p", "create parent directories as needed"},
			{"-m", "set specific file permissions"},
			{"-v", "provide confirmation by printing a message for every directory created"},
			{"-Z", "set the SELinux security context"}
		}
	};
	commandRegistry["touch"] = {
		"touch",
		"Create empty files or update the access and modification timestamps of existing ones",
		{
			{"-a", "changes only the access time"},
			{"-m", "changes only the modification time"},
			{"-x", "does not create the file if it doesn't already exist"}
		}
	};
}
