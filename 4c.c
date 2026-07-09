#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];
    int num1, num2;
    char op;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8081);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return 1;
    }

    printf("Enter first number: ");
    scanf("%d", &num1);
    printf("Enter second number: ");
    scanf("%d", &num2);
    printf("Enter operator: ");
    scanf(" %c", &op);

    sprintf(buffer, "%d %d %c", num1, num2, op);

    send(sockfd, buffer, strlen(buffer) + 1, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    
    printf("\nExpected response from server:\n%s\n", buffer);

    close(sockfd);
    return 0;
}