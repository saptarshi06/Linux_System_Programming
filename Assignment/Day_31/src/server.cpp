#include <iostream>
#include <cstring>
#include <thread>
#include <unistd.h>
#include <vector>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <stdexcept>
#include <mutex>
#include <algorithm>

#define BUFFER_SIZE 1024
#define PORT 4003

using namespace std;

// Global list for broadcasting
vector<int> all_clients;
mutex clients_mtx;

class SocketException : public runtime_error
{
public:
    explicit SocketException(const string &msg) : runtime_error(msg) {}
};

class ClientHandler
{
public:
    static void handleClient(int client_fd)
    {
        char buffer[BUFFER_SIZE];
        string client_label = "[Client " + to_string(client_fd) + "]";

        while (true)
        {
            memset(buffer, 0, BUFFER_SIZE);
            ssize_t bytes = read(client_fd, buffer, BUFFER_SIZE);

            if (bytes <= 0)
            {
                //lock_guard<mutex> lock(clients_mtx);
                //all_clients.erase(remove(all_clients.begin(), all_clients.end(), client_fd), all_clients.end());
                break;
            }

            // Output for Server Console
            cout << client_label << ": " << buffer << endl;

            // Broadcatsing
            string self_msg = client_label + ": " + buffer + "\n";
            string other_msg = "message from " + client_label + ": " + buffer + "\n";

            lock_guard<mutex> lock(clients_mtx);
            for (int fd : all_clients)
            {
                if (fd != client_fd)
                    write(fd, self_msg.c_str(), self_msg.size());
                //else
                //  write(fd, other_msg.c_str(), other_msg.size());
            }
        }
        close(client_fd);
    }
};

class TcpTheadServer
{
private:
    int server_fd;

public:
    TcpTheadServer() : server_fd(-1) {}
    ~TcpTheadServer()
    {
        if (server_fd != -1)
            close(server_fd);
    }

    void setup()
    {
        //Serfer file descriptor
        server_fd = socket(AF_INET, SOCK_STREAM, 0);
        int opt = 1;
        setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = INADDR_ANY;
        addr.sin_port = htons(PORT);

        if (bind(server_fd, (sockaddr *)&addr, sizeof(addr)) < 0)
            throw SocketException("Bind failed");
        if (listen(server_fd, 10) < 0)
            throw SocketException("Listen failed");
        cout << "Chat Server listening on port: " << PORT << endl;
    }

    void run()
    {
        while (true)
        {
            int client_fd = accept(server_fd, nullptr, nullptr);
            if (client_fd < 0)
                continue;

            {
                lock_guard<mutex> lock(clients_mtx);
                all_clients.push_back(client_fd);
            }
            thread(ClientHandler::handleClient, client_fd).detach();
        }
    }
};

int main()
{
    try
    {
        TcpTheadServer tsvr;
        tsvr.setup();
        tsvr.run();
    }
    catch (const SocketException &e)
    {
        cerr << "Error: " << e.what() << endl;
    }
    return 0;
}