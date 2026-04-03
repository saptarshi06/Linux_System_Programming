#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <cstring>

using namespace std;

#define SERVER_IP "127.0.0.1"
#define UDP_PORT 9100
#define MAX_BUFFER 1024

class DeviceClient {
private:
    string patientID;
    int sockfd;
    sockaddr_in serverAddr{};

public:
    DeviceClient(const string& id) : patientID(id) {
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) { perror("socket"); exit(1); }

        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(UDP_PORT);
        inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);

        srand(time(0));
    }

    void sendVitals() {
        char buffer[MAX_BUFFER];
        while (true) {
            float hr = 60 + rand() % 80;
            float bpS = 100 + rand() % 40;
            float bpD = 60 + rand() % 30;
            float temp = 36 + rand() % 5;

            snprintf(buffer, MAX_BUFFER, "%s %.2f %.2f %.2f %.2f",
                     patientID.c_str(), hr, bpS, bpD, temp);

            sendto(sockfd, buffer, strlen(buffer), 0,
                   (struct sockaddr*)&serverAddr, sizeof(serverAddr));

            usleep(500000);
        }
        close(sockfd);
    }
};

int main() {
    string id;
    cout << "Enter patient ID: ";
    cin >> id;

    DeviceClient device(id);
    device.sendVitals();
    return 0;
}