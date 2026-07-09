#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    printf("Voting Server is ready...\n");
    recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&client_addr, &addr_len);
    
    char response[1024];
    if (strcmp(buffer, "1") == 0 || strcmp(buffer, "2") == 0 || strcmp(buffer, "3") == 0) {
        sprintf(response, "Vote recorded for Candidate %s", buffer);
    } else strcpy(response, "Invalid vote");
    printf("Received vote for candidate %s\n", buffer);
    sendto(sockfd, response, strlen(response) + 1, 0, (struct sockaddr*)&client_addr, addr_len);
    
    close(sockfd);
    return 0;
}