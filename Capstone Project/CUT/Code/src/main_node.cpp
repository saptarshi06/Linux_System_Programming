#include <iostream>
#include <string>
#include <limits>

#include <client/NodeAgent.h>

using namespace std;

//Validates and cleans user input to prevent infinite loops on non-integer entries
static int readChoice() {
    int c;
    cout << "Enter choice: ";
    
    if (!(cin >> c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    
    return c;
}

static void userMenu(NodeAgent& agent, const string& myId) {
    while (true) {
        cout << "\n=====================================================\n";
        cout << "\t___[User Menu of " << myId << "]___\n\n";
        cout << "1. Connect to other user\n";
        cout << "2. Activate Policy\n";
        cout << "3. Deactivate Policy\n";
        cout << "4. Check current Policy\n";
        cout << "5. Change Policy\n";
        cout << "6. Exit\n";
        cout << "\n=====================================================\n";

        int ch = readChoice();

        if (ch == 1) {
            string target;
            cout << "Enter target user ID: ";
            cin >> target;

            string reply;
            if (!agent.sendSessionRequest(myId, target, reply)) {
                cout << "Server disconnected.\n";
                return;
            }

            cout << reply << "\n";
        }
        else if (ch == 2) {
            cout << "\nActivate Policy\n";
            cout << "1. Comprehensive\n";
            cout << "2. Granular\n";

            int p = readChoice();

            string reply;

            if (p == 1) {
                if (!agent.deployComprehensivePolicy(myId, reply)) {
                    cout << "Server disconnected.\n";
                    return;
                }
                cout << reply << "\n";
            }
            else if (p == 2) {
                string blocked;
                cout << "Enter blocked IDs (comma separated): ";
                cin >> blocked;

                if (!agent.deployGranularPolicy(myId, blocked, reply)) {
                    cout << "Server disconnected.\n";
                    return;
                }
                cout << reply << "\n";
            }
            else {
                cout << "Invalid policy choice.\n";
            }
        }
        else if (ch == 3) {
            string reply;
            if (!agent.retractPolicy(myId, reply)) {
                cout << "Server disconnected.\n";
                return;
            }
            cout << reply << "\n";
        }
        else if (ch == 4) {
            string reply;
            if (!agent.checkPolicyStatus(myId, reply)) {
                cout << "Server disconnected.\n";
                return;
            }
            cout << reply << "\n";
        }
        else if (ch == 5) {
            cout << "To Change the policy: First DEACTIVATE current policy, then ACTIVATE new policy.\n";
        }
        else if (ch == 6) {
            return;
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
}

int main() {
    // Initializes the network client with the target server's IP and port
    NodeAgent agent("127.0.0.1", 9090);

    if (!agent.connectToServer()) {
        cout << "Could not connect to server.\n";
        return 1;
    }

    while (true) {
        cout << "\n****************************************************\n";
        cout << "\t___[Main Menu]___\n\n";
        cout << "1. Registered user\n";
        cout << "2. New user\n";
        cout << "3. Exit\n";
        cout << "\n****************************************************\n";

        int ch = readChoice();

        if (ch == 1) {
            string id;
            cout << "Enter ID: ";
            cin >> id;

            string reply;
            if (!agent.checkRegistered(id, reply)) {
                cout << "Server disconnected.\n";
                break;
            }

            // Orchestrates the transition from authentication to the authenticated user's command loop
            if (reply == "OK") {
                cout << "Login successful.\n";
                userMenu(agent, id);
            }
            else if (reply == "NOT_REGISTERED") {
                cout << "Error: Register First.\n";
            }
            else if (reply == "NOT_AUTHORIZED") {
                cout << "Not authorized.\n";
            }
            else {
                cout << reply << "\n";
            }
        }
        else if (ch == 2) {
            string id;
            cout << "Enter your ID: ";
            cin >> id;

            string reply;
            if (!agent.registerNode(id, reply)) {
                cout << "Server disconnected.\n";
                break;
            }

            if (reply.rfind("REGISTERED", 0) == 0) {
                cout << "Register successfully.\n";
            } else {
                cout << reply << "\n";
            }
        }
        else if (ch == 3) {
            cout << "Exiting...\n";
            break;
        }
        else {
            cout << "Invalid choice.\n";
        }
    }

    agent.closeConnection();
    return 0;
}