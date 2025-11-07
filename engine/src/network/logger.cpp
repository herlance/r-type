/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** logger.cpp
*/

#include "../../../engine/include/network/logger.hpp"
#include <fstream>
#include <mutex>

static std::mutex g_log_mtx;
static std::ofstream g_log("network.log", std::ios::app);
void logf(const char* lvl, const std::string& m){
    std::lock_guard<std::mutex> lg(g_log_mtx);
    g_log << "[" << lvl << "] " << m << "\n";
    g_log.flush();
}
void LOG_INFO(const std::string& m) {
    logf("INFO", m);
}
void LOG_WARN(const std::string& m) {
    logf("WARN", m);
}
void LOG_ERR(const std::string& m) {
    logf("ERR", m);
}