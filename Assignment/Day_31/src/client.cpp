#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 4003

using namespace std;

class TcpClient {
private:
    int sock_fd;
    string server_ip;
public:
    explicit TcpClient(const string &ip) : sock_fd(-1), server_ip(ip) {}
    
    void connection() {
        sockaddr_in addr{};
        sock_fd = socket(AF_INET, SOCK_STREAM, 0);

        addr.sin_family = AF_INET;
        addr.sin_port = htons(SERVER_PORT);
    
        inet_pton(AF_INET, server_ip.c_str(), &addr.sin_addr);
        connect(sock_fd, (sockaddr *)&addr, sizeof(addr));
        
        cout << "Connected to "<<SERVER_PORT<<"! (Ctrl+Z to suspend, Ctrl+C to exit)" << endl;
    }

    void startCommun() {
        fd_set master;
        char buffer[BUFFER_SIZE];

        
        while (true) {
            string prompt = "[Client " + to_string(sock_fd) + "]: ";
            cout << prompt << flush;
            FD_ZERO(&master);
            FD_SET(0, &master);       // 0 is the Standard Input (Keyboard) to the set
            FD_SET(sock_fd, &master); // CHANGE: Add the socket to the set so we can listen for broadcasts

            // Wait until the keyboard OR the socket has something for us to do
            if (select(sock_fd + 1, &master, NULL, NULL, NULL) < 0) break;

            // CHANGE: NEW BLOCK to handle incoming broadcasts from other clients
            if (FD_ISSET(sock_fd, &master)) {
                memset(buffer, 0, BUFFER_SIZE);
                int bytes = read(sock_fd, buffer, BUFFER_SIZE);
                if (bytes <= 0) { // Server went down or connection lost
                    cout << "Connection lost." << endl;
                    break;
                }
                // Print whatever the server broadcasted (which is already formatted)
                cout << buffer; 
            }

            // Check if user typed a message
            if (FD_ISSET(0, &master)) {
                memset(buffer, 0, BUFFER_SIZE);
                if (!cin.getline(buffer, BUFFER_SIZE)) break;
                write(sock_fd, buffer, strlen(buffer)); // Send your text to the server
            }
        }
    }
};

int main(int argc, char *argv[]) {
    // CHANGE: Default to 127.0.0.1 if no IP is provided for easier testing
    string ip = (argc == 2) ? argv[1] : "127.0.0.1";
    TcpClient cl(ip);
    cl.connection();
    cl.startCommun();
    return 0;
}

// #include <iostream>
// #include <cstring>
// #include <thread>
// #include <unistd.h>
// #include <vector>
// #include <arpa/inet.h>
// #include <sys/socket.h>
// #include <stdexcept>
// #include <mutex>
// #include <algorithm>

// #define BUFFER_SIZE 1024
// #define PORT 4003

// using namespace std;

// vector<int> all_clients;
// mutex clients_mtx;

// class ClientHandler {
// public:
//     static void handleClient(int client_fd) {
//         char buffer[BUFFER_SIZE];
//         string client_label = "[client " + to_string(client_fd) + "]";
        
//         while(true) {
//             memset(buffer, 0, BUFFER_SIZE);
//             ssize_t bytes = read(client_fd, buffer, BUFFER_SIZE);
            
//             if(bytes <= 0) {
//                 lock_guard<mutex> lock(clients_mtx);
//                 all_clients.erase(remove(all_clients.begin(), all_clients.end(), client_fd), all_clients.end());
//                 close(client_fd);
//                 break;
//             }

//             // Prepare formats
//             string msg_content = string(buffer);
//             string self_msg = client_label + ": " + msg_content + "\n";
//             string other_msg = "message from " + client_label + ": " + msg_content + "\n";

//             // The Broadcast Loop
//             lock_guard<mutex> lock(clients_mtx);
//             for(int fd : all_clients) {
//                 if(fd == client_fd) 
//                     write(fd, self_msg.c_str(), self_msg.size()); // To Sender
//                 else 
//                     write(fd, other_msg.c_str(), other_msg.size()); // To Everyone Else
//             }
//         }
//     }
// };

// class TcpThreadServer {
// private: int server_fd;
// public:
//     TcpThreadServer() : server_fd(-1) {}
//     void setup() {
//         server_fd = socket(AF_INET, SOCK_STREAM, 0);
//         int opt = 1;
//         setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
//         sockaddr_in addr{AF_INET, htons(PORT), INADDR_ANY};
//         bind(server_fd, (sockaddr *)&addr, sizeof(addr));
//         listen(server_fd, 10);
//         cout << "Server Live on " << PORT << endl;
//     }
//     void run() {
//         while(true) {
//             int c_fd = accept(server_fd, nullptr, nullptr);
//             if(c_fd < 0) continue;
//             {
//                 lock_guard<mutex> lock(clients_mtx);
//                 all_clients.push_back(c_fd);
//             }
//             thread(ClientHandler::handleClient, c_fd).detach();
//         }
//     }
// };

// int main() {
//     TcpThreadServer srv;
//     srv.setup();
//     srv.run();
//     return 0;
// }