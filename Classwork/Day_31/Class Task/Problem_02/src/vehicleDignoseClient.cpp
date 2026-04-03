
#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <cstring>


using namespace std;


#define SERVER_IP "127.0.0.1"
#define UDP_PORT 9000
#define MAX_BUFFER 1024


class VehicleClient {
private:
    string vehicleID;
    int sockfd;
    sockaddr_in serverAddr{};


public:
    VehicleClient(const string& id) : vehicleID(id) {
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) { perror("socket"); exit(1); }


        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(UDP_PORT);
        inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);


        srand(time(0));
    }


    void sendTelemetry() {
        char buffer[MAX_BUFFER];
        while (true) {
            float speed = rand() % 220;       // random speed
            float temp = 70 + rand() % 60;    // random temp
            int rpm = 500 + rand() % 5000;    // random RPM


            snprintf(buffer, MAX_BUFFER, "%s %.2f %.2f %d",
                     vehicleID.c_str(), speed, temp, rpm);


            sendto(sockfd, buffer, strlen(buffer), 0,
                   (struct sockaddr*)&serverAddr, sizeof(serverAddr));


            usleep(500000); // send every 0.5s
        }
        close(sockfd);
    }
};


int main() {
    string id;
    cout << "Enter vehicle ID: ";
    cin >> id;


    VehicleClient client(id);
    client.sendTelemetry();


    return 0;
}



/*
#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <iomanip>
#include <csignal>

using namespace std;

#define SERVER_IP "127.0.0.1"
#define UDP_PORT 9000
#define MAX_BUFFER 1024

class VehicleClient {
private:
    string vehicleID;
    int sockfd;
    sockaddr_in serverAddr{};
    bool running = true;

    static void signalHandler(int signum) {
        cout << "\nCtrl+C received. Shutting down gracefully..." << endl;
        exit(0);
    }

public:
    VehicleClient(const string& id) : vehicleID(id) {
        signal(SIGINT, signalHandler);
        
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) { 
            perror("socket"); 
            exit(1); 
        }

        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(UDP_PORT);
        inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);
        
        cout << "\nVehicle '" << vehicleID << "' telemetry started" << endl;
        cout << "   Press Ctrl+C to stop" << endl;
    }

    ~VehicleClient() {
        if (sockfd >= 0) close(sockfd);
    }

    void sendTelemetry() {
        srand(time(nullptr) ^ getpid());
        
        int packetCount = 0;
        while (running) {
            float speed = 30 + (rand() % 170);
            float temp = 75 + (rand() % 45);
            int rpm = 800 + (rand() % 5500);

            char buffer[MAX_BUFFER];
            snprintf(buffer, MAX_BUFFER, "%s %.1f %.1f %d",
                     vehicleID.c_str(), speed, temp, rpm);

            int sent = sendto(sockfd, buffer, strlen(buffer), 0,
                            (struct sockaddr*)&serverAddr, sizeof(serverAddr));
            
            if (sent > 0) {
                packetCount++;
                if (packetCount % 20 == 0) {
                    cout << "\rSent " << packetCount << " packets..." << flush;
                }
            }

            usleep(500000);
        }
    }
};

int main() {
    string id;
    cout << "Enter vehicle ID (e.g., V1001): ";
    getline(cin >> ws, id);
    
    if (id.empty()) {
        cout << "Vehicle ID cannot be empty!" << endl;
        return 1;
    }

    VehicleClient client(id);
    client.sendTelemetry();
    return 0;
}
*/