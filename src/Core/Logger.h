#pragma once
#include <string>
#include <fstream>
#include <chrono>

class Logger {
public:
    static void Initialize();
    static void Shutdown();

    static void Log(const std::string& message);
    static void LogError(const std::string& message);
    static void LogWarning(const std::string& message);
    static void LogSuccess(const std::string& message);

private:
    static std::ofstream logFile;
    static bool initialized;

    static std::string GetTimestamp();
};
