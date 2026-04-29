#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter candidate number (1, 2, or 3): ");
    scanf("%s", buffer);

    sendto(sockfd, buffer, strlen(buffer) + 1, 0, (struct sockaddr*)&server_addr, sizeof(server_addr));

    recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
    printf("Server replies: %s\n", buffer);

    close(sockfd);
    return 0;
}