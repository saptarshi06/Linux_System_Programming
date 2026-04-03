#include <iostream>
#include <unistd.h>
#include <cstring>
#include <arpa/inet.h>

#define PORT 9090
#define BUFFER 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Connection failed");
        return 1;
    }

    char buf[BUFFER];
    while (true) {
        // Read from server
        memset(buf, 0, BUFFER);
        int bytesRead = read(sock, buf, BUFFER - 1);
        if (bytesRead <= 0) break; // Server closed connection

        std::cout << buf;

        // If the server is asking for input (indicated by ':' in your code)
        if (strchr(buf, ':')) {
            std::string input;
            std::getline(std::cin, input);
            input += "\n"; // Server expects a newline to finish recvLine()
            write(sock, input.c_str(), input.size());
        }
    }


    close(sock);
    return 0;
}