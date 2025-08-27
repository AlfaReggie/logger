#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
#include <unistd.h>

std::string getMemoryUsage() {
    
    std::ifstream file("/proc/meminfo");
    std::string line;
    long memTotal{}, memFree{};

    while (std::getline(file, line)) {
        if (line.find("MemTotal:") == 0) {
            std::stringstream ss(line);
            std::string tmp;
            ss >> tmp >> memTotal;
        }
        if (line.find("MemAvailable:") == 0) {
            std::stringstream ss(line);
            std::string tmp;
            ss >> tmp >> memFree;
        }
    }

    long used = memTotal - memFree;
    return "RAM: " + std::to_string(used / 1024) + " MB used";
}

std::string getCurrentTime() {
    std::time_t now = std::time(nullptr);
    char buf[64];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return std::string(buf);
}

int main() {

    const std::string logFile{"logs/system.log"};

    if (access("logs", F_OK) != 0) {
    int result = system("mkdir -p logs");
    if (result != 0) {
        std::cerr << "Can't create logs directory\n";
        return 1;
    }
    std::cout << "Directory logs created\n";
}

    std::ofstream log(logFile, std::ios::app);

    const int intervalSec{3};

    if (!log.is_open()) {
        std::cerr << "Can't open log file " << logFile << "\n";
        return 1;
    }

    std::cout << "Logger has run. Write to: " << logFile << "\n";

    for (int i = 0; i < 10; ++i) {
        std::string message = "[" + getCurrentTime() + "] " + getMemoryUsage() + "\n";
        
        log << message;
        log.flush();

        std::cout << message;
        sleep(intervalSec);
    }

    log.close();
    std::cout << "Logger has finish.\n";

    return 0;
}