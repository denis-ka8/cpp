#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <vector>
#include <map>

class FileManager;

struct Command {
	std::string name;
	std::string description;
	std::map<std::string, std::string> options;
	std::function<void(FileManager&, const std::vector<std::string>&)> handler;
};

class FileManager {
private:
	std::string currentPath;
	std::map<std::string, Command> commandRegistry;

public:
	FileManager();
	std::string getCurrentPath();
	void initCommands();
	void executeCommand(const std::string& command);
	void showHelp();
	
	void handleLs(std::vector<std::string> args);
	// other handlers, rename to handleX
	void listFiles();
	void changeDirectory(const std::string& path);
};

#endif