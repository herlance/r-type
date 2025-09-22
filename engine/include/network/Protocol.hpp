#include <cstdint>
#include <map>
#include <string>
#include <iostream>
#include <unordered_map>
#include <stdexcept>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

enum class MessageType : uint8_t {
    HELLO = 0x01,
    HELLO_ACK = 0x02,
    INPUT = 0x03,
    SNAPSHOT = 0x04,
    DISCONNECT = 0x05
};

struct MessageSpec {
    std::string name;
    uint16_t size;
};

class Protocol {
public:
    Protocol();
    const MessageSpec& getSpec(MessageType type) const;
    void printDoc() const;

private:
    std::map<MessageType, MessageSpec> _messages;
};

class Server {
    private:
        int sock;
        Protocol protocol;
        int port;

    public:
        Server(int po);
        void run();
        void sendWelcome(sockaddr_in& client_addr, socklen_t addr_len);
};