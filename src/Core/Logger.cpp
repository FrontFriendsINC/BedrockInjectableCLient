#include "Logger.h"
#include <iostream>
#include <windows.h>

std::ofstream Logger::logFile;
bool Logger::initialized = false;

std::string Logger::GetTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&time));
    return std::string(buffer);
}

void Logger::Initialize() {
    if (initialized) return;

    logFile.open("MineHook.log", std::ios::app);
    if (logFile.is_open()) {
        logFile << "\n[" << GetTimestamp() << "] === MineHook Started ===" << std::endl;
        logFile.flush();
        initialized = true;
    }
}

void Logger::Shutdown() {
    if (logFile.is_open()) {
        logFile << "[" << GetTimestamp() << "] === MineHook Stopped ===" << std::endl;
        logFile.close();
    }
    initialized = false;
}

void Logger::Log(const std::string& message) {
    if (!initialized || !logFile.is_open()) return;
    logFile << "[" << GetTimestamp() << "] [INFO] " << message << std::endl;
    logFile.flush();
}

void Logger::LogError(const std::string& message) {
    if (!initialized || !logFile.is_open()) return;
    logFile << "[" << GetTimestamp() << "] [ERROR] " << message << std::endl;
    logFile.flush();
}

void Logger::LogWarning(const std::string& message) {
    if (!initialized || !logFile.is_open()) return;
    logFile << "[" << GetTimestamp() << "] [WARNING] " << message << std::endl;
    logFile.flush();
}

void Logger::LogSuccess(const std::string& message) {
    if (!initialized || !logFile.is_open()) return;
    logFile << "[" << GetTimestamp() << "] [SUCCESS] " << message << std::endl;
    logFile.flush();
}
