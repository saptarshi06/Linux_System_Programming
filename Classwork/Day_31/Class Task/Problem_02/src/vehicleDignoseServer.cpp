/*
Problem 2: Automotive – Vehicle Diagnostic Telemetry
System
Scenario
An automotive test lab collects diagnostic data from multiple vehicles during real-time
testing.
Requirements
Each vehicle sends periodic diagnostic metrics (speed, temperature, RPM).
A central server aggregates and stores these metrics.
Engineers may request historical data for a specific vehicle.
Data volume is high and continuous.

Constraints / Hints
Not all diagnostic packets are equally important
Data must be timestamped and grouped per vehicle
Server should not block due to slow clients
Old data should be archived to files

Expected Thinking Areas
UDP vs TCP for streaming telemetry
Circular buffers or queues
File rotation strategies
STL container selection
Handling packet ordering and loss
*/



#include <iostream>
#include <unordered_map>
#include <deque>
#include <fstream>
#include <thread>
#include <mutex>
#include <arpa/inet.h>
#include <unistd.h>
#include <vector>


using namespace std;


#define UDP_PORT 9000
#define MAX_BUFFER 1024
#define MAX_HISTORY 100


struct Telemetry {
    time_t timestamp;
    float speed;
    float temperature;
    int rpm;
};


class VehicleMonitor {
private:
    // -----Map structure----- //
    // Map[string, Deque[Telemetry Structure]]
    unordered_map<string, deque<Telemetry>> vehicleData;
    mutex dataMutex;


public:
    void addTelemetry(const string& vehicleID, const Telemetry& t) {
        lock_guard<mutex> lock(dataMutex);
        auto& dq = vehicleData[vehicleID];
        dq.push_back(t);


        if (dq.size() > MAX_HISTORY) {
            // Log to archive
            ofstream out(vehicleID + "_archive.txt", ios::app);
            Telemetry old = dq.front();
            dq.pop_front();
            out << old.timestamp << " " << old.speed << " " 
                << old.temperature << " " << old.rpm << "\n";
        }


        if (t.speed > 200 || t.temperature > 120) {
            cout << "\n[ALERT] Vehicle " << vehicleID << " High Speed/Temp!" << endl;
        }
    }


    void printVehicleData(const string& vehicleID) {
        lock_guard<mutex> lock(dataMutex);
        if (vehicleData.count(vehicleID)) {
            cout << "\n--- History for " << vehicleID << " ---" << endl;
            for (auto& t : vehicleData[vehicleID]) {
                cout << "Time: " << t.timestamp << " | Spd: " << t.speed 
                     << " | Temp: " << t.temperature << " | RPM: " << t.rpm << endl;
            }
        } else {
            cout << "No data found for " << vehicleID << endl;
        }
    }
};


class Server {
private:
    VehicleMonitor monitor;


    // UDP Listener: Runs in its own thread
    void udpListener() {
        int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        sockaddr_in serverAddr{}, clientAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(UDP_PORT);
        serverAddr.sin_addr.s_addr = INADDR_ANY;


        bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));


        char buffer[MAX_BUFFER];
        socklen_t addrLen = sizeof(clientAddr);


        while (true) {
            int n = recvfrom(sockfd, buffer, MAX_BUFFER - 1, 0, (struct sockaddr*)&clientAddr, &addrLen);
            if (n > 0) {
                buffer[n] = '\0';
                char id_buf[100];
                float speed, temp;
                int rpm;
                
                // sscanf to convert into a char array, then convert to string
                if (sscanf(buffer, "%s %f %f %d", id_buf, &speed, &temp, &rpm) == 4) {
                    string vehicleID(id_buf);
                    Telemetry t{ time(nullptr), speed, temp, rpm };
                    monitor.addTelemetry(vehicleID, t);
                }
            }
        }
    }


public:
    void start() {
        // Start the listener thread
        thread(&Server::udpListener, this).detach();

        // Main thread handles vehicleID input
        string vId;
        while (true) {
            cout << "\nEnter Vehicle ID to query (or 'exit'): ";
            cin >> vId;
            if (vId == "exit") break;
            monitor.printVehicleData(vId);
        }
    }
};


int main() {
    Server server;
    server.start();
    return 0;
}

// Below mentioned code is very accurate
/*
#include <iostream>
#include <unordered_map>
#include <deque>
#include <fstream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <arpa/inet.h>
#include <unistd.h>
#include <vector>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <fcntl.h>
#include <sys/time.h>

using namespace std;

#define UDP_PORT 9000
#define MAX_BUFFER 1024
#define MAX_HISTORY 100

struct Telemetry {
    time_t timestamp;
    float speed;
    float temperature;
    int rpm;
    
    string toString() const {
        stringstream ss;
        ss << "[" << put_time(localtime(&timestamp), "%H:%M:%S") << "] "
           << "Speed: " << fixed << setprecision(1) << speed 
           << " | Temp: " << temperature 
           << " | RPM: " << rpm;
        return ss.str();
    }
};

class VehicleMonitor {
private:
    unordered_map<string, deque<Telemetry>> vehicleData;
    mutex dataMutex;
    string archiveDir = "./archives/";

public:
    VehicleMonitor() {
        system("mkdir -p archives");
    }

    void addTelemetry(const string& vehicleID, const Telemetry& t) {
        lock_guard<mutex> lock(dataMutex);
        auto& dq = vehicleData[vehicleID];
        dq.push_back(t);

        if (dq.size() > MAX_HISTORY) {
            Telemetry old = dq.front();
            dq.pop_front();
            
            thread([this, vehicleID, old]() {
                string filename = archiveDir + vehicleID + "_" + 
                                to_string(old.timestamp) + ".txt";
                ofstream out(filename, ios::app);
                if (out) {
                    out << old.timestamp << " " << old.speed << " " 
                        << old.temperature << " " << old.rpm << "\n";
                }
            }).detach();
        }

        if (t.speed > 200 || t.temperature > 120) {
            cout << "\nALERT: Vehicle " << vehicleID 
                 << " - " << t.toString() << endl;
        } else {
            cout << "\rReceived: " << vehicleID << " - " << t.toString() << flush;
        }
    }

    void printVehicleData(const string& vehicleID) {
        lock_guard<mutex> lock(dataMutex);
        auto it = vehicleData.find(vehicleID);
        if (it != vehicleData.end() && !it->second.empty()) {
            cout << "\n=== History for " << vehicleID << " (Last " 
                 << it->second.size() << " records) ===" << endl;
            for (const auto& t : it->second) {
                cout << "  " << t.toString() << endl;
            }
        } else {
            cout << "\nNo data found for vehicle '" << vehicleID << "'" << endl;
            cout << "   Available vehicles: ";
            for (const auto& pair : vehicleData) {
                cout << pair.first << " ";
            }
            cout << endl;
        }
    }

    void listAllVehicles() {
        lock_guard<mutex> lock(dataMutex);
        if (vehicleData.empty()) {
            cout << "\nNo vehicles connected yet." << endl;
        } else {
            cout << "\nConnected Vehicles (" << vehicleData.size() << "):" << endl;
            for (const auto& pair : vehicleData) {
                cout << "  - " << pair.first << " (" << pair.second.size() << " records)" << endl;
            }
        }
    }
};

class Server {
private:
    VehicleMonitor monitor;
    bool running = true;

    void udpListener() {
        int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) {
            perror("socket failed");
            return;
        }

        int flags = fcntl(sockfd, F_GETFL, 0);
        fcntl(sockfd, F_SETFL, flags | O_NONBLOCK);

        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(UDP_PORT);
        serverAddr.sin_addr.s_addr = INADDR_ANY;

        if (bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
            perror("bind failed");
            close(sockfd);
            return;
        }

        cout << "\nServer listening on UDP port " << UDP_PORT << endl;
        cout << "   Run client with: ./client <vehicle_id>" << endl;

        char buffer[MAX_BUFFER];
        sockaddr_in clientAddr{};
        socklen_t addrLen = sizeof(clientAddr);

        while (running) {
            int n = recvfrom(sockfd, buffer, MAX_BUFFER - 1, 0, 
                           (struct sockaddr*)&clientAddr, &addrLen);
            if (n > 0) {
                buffer[n] = '\0';
                char id_buf[100];
                float speed, temp;
                int rpm;
                
                if (sscanf(buffer, "%s %f %f %d", id_buf, &speed, &temp, &rpm) == 4) {
                    string vehicleID(id_buf);
                    Telemetry t{ time(nullptr), speed, temp, rpm };
                    monitor.addTelemetry(vehicleID, t);
                }
            }
            usleep(1000);
        }
        close(sockfd);
    }

public:
    void start() {
        thread listener(&Server::udpListener, this);
        
        this_thread::sleep_for(chrono::milliseconds(500));
        
        cout << "\nVehicle Diagnostic Server v2.0" << endl;
        cout << "=================================" << endl;
        monitor.listAllVehicles();

        string cmd;
        while (running) {
            cout << "\n> Enter vehicle ID, 'list', or 'exit': ";
            cin >> cmd;
            
            if (cmd == "exit") {
                running = false;
                break;
            } else if (cmd == "list") {
                monitor.listAllVehicles();
            } else {
                monitor.printVehicleData(cmd);
            }
        }
        
        listener.join();
        cout << "\nServer shutdown complete." << endl;
    }
};

int main() {
    try {
        Server server;
        server.start();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
*/