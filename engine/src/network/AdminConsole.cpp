/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** AdminConsole.cpp
*/

#include "../../../engine/include/network/AdminConsole.hpp"
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <iostream>
#include <sstream>

AdminConsole::AdminConsole(unsigned short port)
: _port(port)
{}

AdminConsole::~AdminConsole()
{
    stop();
}

void AdminConsole::setKickCallback(std::function<void(int)> cb) {
    _kickCb = std::move(cb);
}
void AdminConsole::setShutdownCallback(std::function<void()> cb) {
    _shutdownCb = std::move(cb);
}
void AdminConsole::setListPlayersCallback(std::function<std::string()> cb) {
    _listPlayersCb = std::move(cb);
}
void AdminConsole::setListRoomsCallback(std::function<std::string()> cb) {
    _listRoomsCb  = std::move(cb);
}

void AdminConsole::start()
{
    if (_running.load(std::memory_order_relaxed)) return;
    _running.store(true, std::memory_order_relaxed);
    _thread = std::thread(&AdminConsole::run, this);
}

void AdminConsole::stop()
{
    if (!_running.load(std::memory_order_relaxed)) return;
    _running.store(false, std::memory_order_relaxed);
    if (_listenFd != -1) {
        close(_listenFd);
        _listenFd = -1;
    }
    if (_thread.joinable()) _thread.join();
}

static void setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags != -1) fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void AdminConsole::run()
{
    _listenFd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (_listenFd < 0) {
        std::cerr << "[AdminConsole] socket() failed: " << strerror(errno) << "\n";
        _running.store(false);
        return;
    }

    int opt = 1;
    setsockopt(_listenFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // bind to localhost only
    addr.sin_port = htons(_port);

    if (bind(_listenFd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "[AdminConsole] bind() failed: " << strerror(errno) << "\n";
        close(_listenFd);
        _listenFd = -1;
        _running.store(false);
        return;
    }

    if (listen(_listenFd, 4) < 0) {
        std::cerr << "[AdminConsole] listen() failed: " << strerror(errno) << "\n";
        close(_listenFd);
        _listenFd = -1;
        _running.store(false);
        return;
    }

    setNonBlocking(_listenFd);
    std::cerr << "[AdminConsole] listening on 127.0.0.1:" << _port << "\n";

    while (_running.load(std::memory_order_relaxed)) {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(_listenFd, &rfds);
        timeval tv{1,0}; // 1s timeout
        int ready = select(_listenFd + 1, &rfds, nullptr, nullptr, &tv);
        if (ready < 0) {
            if (errno == EINTR) continue;
            break;
        }
        if (ready == 0) continue; // timeout, loop

        if (FD_ISSET(_listenFd, &rfds)) {
            sockaddr_in clientAddr{};
            socklen_t clientLen = sizeof(clientAddr);
            int clientFd = accept(_listenFd, reinterpret_cast<sockaddr*>(&clientAddr), &clientLen);
            if (clientFd < 0) continue;
            // simple session: read lines, respond, then close
            std::string buffer;
            char tmp[512];
            bool session = true;
            while (session && _running.load(std::memory_order_relaxed)) {
                ssize_t r = recv(clientFd, tmp, sizeof(tmp)-1, 0);
                if (r > 0) {
                    tmp[r] = '\0';
                    buffer.append(tmp, r);
                    // process lines
                    size_t pos;
                    while ((pos = buffer.find_first_of("\r\n")) != std::string::npos) {
                        std::string line = buffer.substr(0, pos);
                        // trim
                        while (!line.empty() && (line.back()=='\r' || line.back()=='\n')) line.pop_back();
                        buffer.erase(0, buffer.find_first_not_of("\r\n", pos));
                        if (line.empty()) continue;

                        std::istringstream iss(line);
                        std::string cmd;
                        iss >> cmd;
                        if (cmd == "help") {
                            std::string resp = "commands: help list_rooms list_players kick <id> shutdown quit\n";
                            send(clientFd, resp.c_str(), resp.size(), 0);
                        } else if (cmd == "list_rooms") {
                            // placeholder: actual implementation should query Monitoring/Hub
                            std::string resp = "OK list_rooms not implemented\n";
                            send(clientFd, resp.c_str(), resp.size(), 0);
                        } else if (cmd == "list_players") {
                            std::string resp = "OK list_players not implemented\n";
                            send(clientFd, resp.c_str(), resp.size(), 0);
                        } else if (cmd == "list_rooms") {
                            std::string resp = _listRoomsCb ? _listRoomsCb() : std::string("OK list_rooms not implemented\n");
                            send(clientFd, resp.c_str(), resp.size(), 0);
                        } else if (cmd == "list_players") {
                            std::string resp = _listPlayersCb ? _listPlayersCb() : std::string("OK list_players not implemented\n");
                            send(clientFd, resp.c_str(), resp.size(), 0);
                         } else if (cmd == "kick") {
                            int id = -1;
                            iss >> id;
                            if (id >= 0 && _kickCb) {
                                _kickCb(id);
                                std::string resp = "OK kicked " + std::to_string(id) + "\n";
                                send(clientFd, resp.c_str(), resp.size(), 0);
                            } else {
                                std::string resp = "ERR invalid id or no kick handler\n";
                                send(clientFd, resp.c_str(), resp.size(), 0);
                            }
                        } else if (cmd == "shutdown") {
                            std::string resp = "OK shutting down\n";
                            send(clientFd, resp.c_str(), resp.size(), 0);
                            if (_shutdownCb) _shutdownCb();
                        } else if (cmd == "quit" || cmd == "exit") {
                            session = false;
                        } else {
                            std::string resp = "ERR unknown command\n";
                            send(clientFd, resp.c_str(), resp.size(), 0);
                        }
                    }
                } else if (r == 0) {
                    break;
                } else {
                    if (errno == EAGAIN || errno == EWOULDBLOCK) {
                        // no data currently
                        std::this_thread::sleep_for(std::chrono::milliseconds(50));
                        continue;
                    }
                    break;
                }
            }
            close(clientFd);
        }
    }

    if (_listenFd != -1) {
        close(_listenFd);
        _listenFd = -1;
    }
    _running.store(false);
    std::cerr << "[AdminConsole] stopped\n";
}