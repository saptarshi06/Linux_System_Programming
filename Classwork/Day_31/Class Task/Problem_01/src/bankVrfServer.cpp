/*
Problem 1: Banking – Distributed Account Verification
System
Scenario
A bank operates multiple ATM kiosks connected to a central validation server. Each ATM
must verify account details and balance before processing transactions.
Requirements
The central server maintains account records on disk.
Multiple ATM clients send account verification requests concurrently.
The server must respond quickly even during peak hours.
Failed or invalid requests must be logged persistently.
Some operations are critical, while others are informational.

Constraints / Hints
●​ Pax must decide:
○​ Which requests require guaranteed delivery
○​ Which can tolerate occasional packet loss
●​ Server must support multiple simultaneous clients
●​ Account data is stored in files, not a database
●​ Efficient lookup is required

Expected Thinking Areas
TCP vs UDP decision
Use of STL containers (map, vector, list)
File locking / synchronization
Request–response protocol design
Error handling and logging
*/


#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <thread>
#include <mutex>
#include <netinet/in.h>
#include <unistd.h>
#include <string>

using namespace std;

#define PORT 8080

class AccountData
{
public:
    int pin;
    int balance;
    string name;
};

class ATMServer
{
private:
    int server_fd;
    unordered_map<int, AccountData> account_DB;
    mutex account_mutex;
    mutex log_mutex;

    void logFailure(const string &msg)
    {
        lock_guard<mutex> lock(log_mutex);
        ofstream log("failed.log", ios::app);
        log << "[LOG]: " << msg << endl;
    }

    void loadAccounts()
    {
        // DB file to store account records
        ifstream in("accounts.db");

        //Create default DB if file does not exist
        if (!in.is_open()){
            ofstream out("accounts.db");

            //     accNo  pin balance name
            out << "1001 1111 50000 Kushal\n";
            out << "1002 2222 42000 Ankan\n";
            out << "1003 3333 60000 Sinj\n";
            out << "1004 4444 35000 Sam\n";                    
            out << "1005 5555 80000 Kaustav\n";
            out.close();

        in.open("accounts.db");
        }
        int acc, pin, bal;
        string name;
        if (!in.is_open())
        {
            cout << "[System] No existing database found.\n";
            return;
        }
        while (in >> acc >> pin >> bal)
        {
            getline(in >> ws, name); // Read name with spaces from file
            account_DB[acc] = {pin, bal, name};
        }
        in.close();
    }

    void saveAccounts()
    {
        ofstream out("accounts.db", ios::trunc);
        if (!out.is_open())
        {
            cerr << "[Critical] Failed to open accounts.db for writing!\n";
            return;
        }

        //acc - Account number
        //data - AccountData Class
        for (auto const &[acc, data] : account_DB)
        {
            out << acc << " " << data.pin << " " << data.balance << " " << data.name << "\n";
        }
        out.close();
    }

    void handleClient(int client_fd)
    {
        char buffer[1024] = {0};
        int bytes = read(client_fd, buffer, sizeof(buffer) - 1);

        if (bytes > 0)
        {
            // ---Account details input---//
            // acc - Account Number
            // pin - Pin
            // amount - Amount to be withdrawn
            // provideName - Name
            int acc, pin, amount;
            string providedName;
            stringstream ss(buffer);

            // Parse the format: acc pin amount name from client socket FD
            if (!(ss >> acc >> pin >> amount >> providedName))
            {
                write(client_fd, "ERR Malformed request\n", 22);
            }
            // Mutex lock used 
            else
            {
                lock_guard<mutex> lock(account_mutex);
                //auto it = account_DB.find(acc);

                // Check if Account ID exists
                if (account_DB.find(acc) == account_DB.end())
                {
                    logFailure("Unknown account ID: " + to_string(acc));
                    write(client_fd, "ERR Authentication Failed\n", 26);
                }
                // Check PIN AND Name
                else if (account_DB[acc].pin != pin || account_DB[acc].name != providedName)
                {
                    logFailure("Auth Failure: Wrong PIN or Name for ID " + to_string(acc));
                    write(client_fd, "ERR Authentication Failed\n", 26);
                }
                // Amount and balance check
                else if (account_DB[acc].balance < amount)
                {
                    logFailure("Funds issue for: " + providedName);
                    write(client_fd, "ERR Insufficient Balance\n", 25);
                }
                else
                {
                    // Success
                    account_DB[acc].balance -= amount;
                    saveAccounts(); // Saving account records in DB file
                    string res = "OK: " + providedName + ", New Balance: " + to_string(account_DB[acc].balance) + "\n";
                    write(client_fd, res.c_str(), res.size());
                }
            }
        }
        close(client_fd);
    }

public:
    void start()
    {
        loadAccounts();
        server_fd = socket(AF_INET, SOCK_STREAM, 0);
        int opt = 1;

        // Used SO_REUSEADDAR, so that sockets can be reusable
        setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        sockaddr_in addr{}; // Initialize all fields to zero
        addr.sin_family = AF_INET;
        addr.sin_port = htons(PORT);
        addr.sin_addr.s_addr = INADDR_ANY;
        bind(server_fd, (sockaddr *)&addr, sizeof(addr));
        listen(server_fd, 5);

        cout << "Bank Server Live on Port " << PORT << "..." << endl;

        while (true)
        {
            int client_fd = accept(server_fd, nullptr, nullptr);
            if (client_fd >= 0)
            {
                //Thread creation
                //Create a new OS thread
                //Run ATMServer::handleClient inside that thread
                thread(&ATMServer::handleClient, this, client_fd).detach();
            }
        }
    }
};

int main()
{
    ATMServer srv;
    srv.start();
    return 0;
}