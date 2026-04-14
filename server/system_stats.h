#ifndef SYSTEM_STATS_H
#define SYSTEM_STATS_H

#include <string>

std::string getCPUUsage();
std::string getMemoryUsage();
std::string getDiskUsage();

std::string getSystemStatsJSON();

#endif