#include "system_stats.h"
#include <windows.h>
#include <sstream>

std::string getCPUUsage() {
    return "20%"; // placeholder
}

std::string getMemoryUsage() {
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(memInfo);
    GlobalMemoryStatusEx(&memInfo);

    int percent = memInfo.dwMemoryLoad;
    return std::to_string(percent) + "%";
}

std::string getDiskUsage() {
    return "35%"; // placeholder
}

std::string getSystemStatsJSON() {
    std::stringstream ss;
    ss << "{";
    ss << "\"cpu\":\"" << getCPUUsage() << "\",";
    ss << "\"memory\":\"" << getMemoryUsage() << "\",";
    ss << "\"disk\":\"" << getDiskUsage() << "\"";
    ss << "}";
    return ss.str();
}