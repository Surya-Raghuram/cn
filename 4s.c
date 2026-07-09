#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr;
    char buffer[1024], response[1024];

    // 1. Socket, Bind, Listen
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8081);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_fd, 1);
    printf("Calculator Server listening...\n");

    // 2. Accept Client
    client_fd = accept(server_fd, NULL, NULL);

    // 3. Receive Data
    recv(client_fd, buffer, sizeof(buffer), 0);
    
    int num1, num2, result;
    char op;
    // Parse the string into variables
    sscanf(buffer, "%d %d %c", &num1, &num2, &op);

    // 4. Calculate
    if (op == '+') result = num1 + num2;
    else if (op == '-') result = num1 - num2;
    else if (op == '*') result = num1 * num2;
    else if (op == '/') {
        if (num2 == 0) {
            strcpy(response, "Error: Division by zero");
            send(client_fd, response, strlen(response) + 1, 0);
            close(client_fd);
            close(server_fd);
            return 0;
        }
        result = num1 / num2;
    } else {
        strcpy(response, "Error: Invalid operator");
        send(client_fd, response, strlen(response) + 1, 0);
        close(client_fd);
        close(server_fd);
        return 0;
    }

    // 5. Send Result
    sprintf(response, "Result = %d", result);
    send(client_fd, response, strlen(response) + 1, 0);

    close(client_fd);
    close(server_fd);
    return 0;
}