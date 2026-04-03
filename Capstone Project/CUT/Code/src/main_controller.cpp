#include <iostream>
#include <server/ConcurrentServer.h>

using namespace std;

int main() {
    string nodesDB = "data/nodesDB.txt";
    string policiesDB = "data/policiesDB.txt";

    ConcurrentServer server(9090, nodesDB, policiesDB);

    if (!server.start()) {
        cout << "Server failed to start.\n";
        return 1;
    }

    server.runEventLoop();
    return 0;
}