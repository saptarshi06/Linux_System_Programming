#include <iostream>
#include <sstream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <string>
using namespace std;

#define PORT 8080

// Helper to ensure we only get valid numbers from the user
int getValidatedInt(string prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            cin.ignore(1000, '\n'); // Clear the buffer for next input
            return val;
        }
        cout << "(!) Please enter a numeric value.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

int main() {
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    sockaddr_in srv_addr{};
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(PORT);
    srv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    inet_pton(AF_INET, "127.0.0.1", &srv_addr.sin_addr);

    if (connect(client_fd, (sockaddr *)&srv_addr, sizeof(srv_addr)) < 0) {
        perror("Connection to Bank failed. Is the server running?");
        return 1;
    }

    cout << "--- ATM Verification System ---\n";

    // Collect Account ID
    int acc = getValidatedInt("Enter Account Number: ");

    // Collect PIN
    int pin = getValidatedInt("Enter PIN: ");

    // Collect Name (Supports spaces)
    string name;
    cout << "Enter Full Name: ";
    getline(cin, name); 

    // Collect Amount
    int amt = getValidatedInt("Enter Amount to Withdraw: ");

    // Package the request
    // Format: <acc> <pin> <amt> <name>
    // Note: We send name last so the server's 'ss >> name' can capture the rest of the stream
    stringstream ss;
    ss << acc << " " << pin << " " << amt << " " << name;
    //ss << acc << " " << pin << " " << amt;
    string req = ss.str();

    // Send to server
    if (write(client_fd, req.c_str(), req.size()) < 0) {
        perror("Failed to send request");
    }

    // 6. Receive and display receipt
    char buffer[1024] = {0};
    int bytes = read(client_fd, buffer, sizeof(buffer) - 1);
    
    if (bytes > 0) {
        cout << "\n[ATM TRANSACTION RESULT]\n" << buffer << endl;
    } else {
        cout << "\n[!] Error: No response from server.\n";
    }

    close(client_fd);
    return 0;
}