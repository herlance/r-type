#include "../include/network/Protocol.hpp"

int main() {
    Server server(12345);
    server.run();
    return 0;
}