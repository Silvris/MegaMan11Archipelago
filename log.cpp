#include <fstream>

void LogToFile(std::string channel, std::string message) {
	std::ofstream logger("mm11_archipelago.log", std::ios::app);
	logger << "[" << channel << "]: " << message << "\n";
	logger.flush();
}

void InitLog() {
	std::ofstream logger("mm11_archipelago.log", std::ios::trunc);
	logger << "[LOG]: Logging initialized.\n";
	logger.flush();
}

