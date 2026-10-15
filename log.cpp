#include <fstream>
static std::ofstream log("mm11_archipelago.log");

void LogToFile(std::string channel, std::string message) {
	log << "[" << channel << "]: " << message << "\n";
}

