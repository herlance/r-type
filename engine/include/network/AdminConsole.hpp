/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** AdminConsole.hpp
*/

#include <functional>
#include <string>
#include <atomic>
#include <thread>

class AdminConsole {
public:
    explicit AdminConsole(unsigned short port = 4321);
    ~AdminConsole();

    void start(); // spawn thread
    void stop();
    void setKickCallback(std::function<void(int)> cb);
    void setShutdownCallback(std::function<void()> cb);

private:
    void run();
    unsigned short _port;
    std::atomic<bool> _running{false};
    std::thread _thread;
    std::function<void(int)> _kickCb;
    std::function<void()> _shutdownCb;
    int _listenFd{-1};
};