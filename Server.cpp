#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <fstream>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>


void server_UDP(int port, char* buffer, int buffer_size)
{
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(sockfd < 0) {
        std::cerr << "Error while creating the socket" << std::endl;
    }
    
    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        std::cerr << "Error: BIND failed" << std::endl;
        close(sockfd);
        return;
    }
    std::cout << "Server started and listen on port 8080..." << std::endl;

    char buffer[1024] = {0};
    struct sockaddr clientaddr;
    socklen_t client_len = sizeof(clientaddr);

    while (true) {
        int n = recvfrom(sockfd, buffer, buffer_size, 0, (struct sockaddr *)&clientaddr, &client_len);
        if (n < 0) {
            perror("REception error");
            continue;
        }
        buffer[n] = '\0';
        std::cout << "Message reçu du client : " << buffer << std::endl;
        sendto(sockfd, "Message reçu par le serveur", 28, MSG_CONFIRM, (const struct sockaddr*)&clientaddr, client_len);
        memset(buffer, 0, sizeof(buffer));
    }

}
