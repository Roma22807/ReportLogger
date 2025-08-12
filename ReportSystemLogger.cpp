#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <string>
#include <windows.h>

class SystemLog {
private:
    std::ofstream logFile;

    std::string getCurTime() {
        auto now = std::chrono::system_clock::now();
        std::time_t time = std::chrono::system_clock::to_time_t(now);
        std::tm localtime;
        localtime_s(&localtime, &time);
        char buffer[80];
        std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localtime);
        return buffer;
    }

public:
    SystemLog(const std::string& filename) {
        logFile.open(filename, std::ofstream::out);
        if (logFile.is_open()) {
            logFile << "\xEF\xBB\xBF";
            log("The report list is working");
            log("All the systems online");
        }
        else {
            std::cerr << "Error: Cannot open log file!\n";
        }
    }

    ~SystemLog() {
        log("The report list running finish");
        std::cout << "The report list running finish\n";
        if (logFile.is_open()) {
            logFile.close();
        }
    }

    void log(const std::string& mess) {
        if (logFile.is_open()) {
            logFile << "[" << getCurTime() << "] " << mess << "\n";
        }
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251); 

    SystemLog logger("log.txt");

    std::cout << "Enter your name:\n";
    std::string name;
    std::cin >> name;
    std::cout << "Enter your last name:\n";
    std::string lastname;
    std::cin >> lastname;
    std::cin.ignore();  

    logger.log("The user entered his name: " + name + " and the last name: " + lastname);

    std::cout << "Now enter your message: (type 'end' to finish)\n";
    std::string line;
    while (true) {
        std::getline(std::cin, line);
        if (line == "end") break;
        logger.log(line);
    }

    return 0;
}