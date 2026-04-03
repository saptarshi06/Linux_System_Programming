/*
Problem 4: Medical – Patient Vital Monitoring System
Scenario
A hospital monitors patient vitals from multiple bedside devices.
Requirements
Devices send continuous vital signals
Alerts must be generated if thresholds are exceeded
Medical staff can request latest snapshot of any patient
System must continue functioning even if some devices disconnect

Constraints / Hints
Latency matters more than reliability for live vitals
Alerts must be reliable
Server must manage per-patient state
System must recover from partial failures

Expected Thinking Areas
Hybrid communication approach
Event-driven server design
Data structures for live state tracking
Timeout handling
Fault tolerance
*/


#include <iostream>
#include <unordered_map>
#include <deque>
#include <ctime>
#include <thread>
#include <mutex>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>

using namespace std;

#define UDP_PORT 9100
#define MAX_BUFFER 1024
#define MAX_HISTORY 50

struct Vitals {
    time_t timestamp;
    float heartRate;
    float bpSystolic;
    float bpDiastolic;
    float temperature;
};

class PatientMonitor {
private:
    unordered_map<string, deque<Vitals>> patientData;
    mutex dataMutex;
    const float MAX_HEART_RATE = 120.0;
    const float MAX_TEMP = 39.0;

public:
    void addVitals(const string& patientID, const Vitals& v) {
        lock_guard<mutex> lock(dataMutex);
        auto& dq = patientData[patientID];
        dq.push_back(v);
        if (dq.size() > MAX_HISTORY) dq.pop_front();

        if (v.heartRate > MAX_HEART_RATE || v.temperature > MAX_TEMP) {
            cout << "ALERT! Patient " << patientID
                 << " HR: " << v.heartRate
                 << " Temp: " << v.temperature << "\n";
            cout.flush();
        }
    }

    void printPatientData(const string& patientID) {
        lock_guard<mutex> lock(dataMutex);
        if (patientData.count(patientID)) {
            for (auto& v : patientData[patientID]) {
                cout << v.timestamp << " " << v.heartRate << " "
                     << v.bpSystolic << " " << v.bpDiastolic << " "
                     << v.temperature << "\n";
            }
        } else {
            cout << "No data for patient " << patientID << "\n";
        }
    }
};

class Server {
private:
    PatientMonitor monitor;
    bool running = true;
    int sockfd;

    void udpListener() {
        sockaddr_in serverAddr{}, clientAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(UDP_PORT);
        serverAddr.sin_addr.s_addr = INADDR_ANY;

        if (bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
            perror("bind"); return;
        }

        fcntl(sockfd, F_SETFL, O_NONBLOCK);
        char buffer[MAX_BUFFER];
        socklen_t addrLen = sizeof(clientAddr);

        while (running) {
            int n = recvfrom(sockfd, buffer, MAX_BUFFER - 1, 0,
                             (struct sockaddr*)&clientAddr, &addrLen);
            if (n > 0) {
                buffer[n] = '\0';
                char id_buf[100];
                float hr, bpS, bpD, temp;
                if (sscanf(buffer, "%s %f %f %f %f", id_buf, &hr, &bpS, &bpD, &temp) == 5) {
                    string patientID(id_buf);
                    Vitals v{ time(nullptr), hr, bpS, bpD, temp };
                    monitor.addVitals(patientID, v);
                }
            }
            usleep(100000);
        }
    }

public:
    Server() {
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) { perror("UDP socket"); exit(1); }
    }

    ~Server() { close(sockfd); }

    void start() {
        cout << "UDP Server running on port " << UDP_PORT << "...\n";
        
        thread udpThread(&Server::udpListener, this);
        udpThread.detach();

        string cmd;
        while (true) {
            cout << "Enter patientID to view or 'exit': ";
            cout.flush();
            cin >> cmd;
            
            if (cmd == "exit") {
                running = false;
                break;
            }
            monitor.printPatientData(cmd);
        }
    }
};

int main() {
    Server server;
    server.start();
    return 0;
}