#include <iostream>
using namespace std;

class Node{
    public:
        int data;
        Node *next;
        Node *prev;

        // Constructor
        Node(int val): data(val), next(nullptr), prev(nullptr) {}
};

class DoubleLL{
    private:
        Node *head;
    public:
        // Constructor
        DoubleLL(): head(nullptr){}
        //Method
        void insertAtFirst(int val){
            Node *nn = new Node(val);
            if(head == nullptr){
                head = nn;
                return;
            }
            nn->next = head;
            head->prev = nn;
            head = nn;
        }

        void insertAtEnd(int val){
            Node *nn = new Node(val);
            if(head == nullptr){
                head = nn;
                return;
            }
            Node *temp = head;
            while(temp->next != nullptr){
                temp = temp->next;
            }
            temp->next = nn;
            nn->prev = temp;
        }

        void deleteNode(int val){
            if (head == nullptr) return;

            Node* temp = head;

            if (temp->data == val) {
                head = temp->next;
                if (head != nullptr){
                    head->prev = nullptr;
                }
                delete temp;
                return;
            }

            while (temp != nullptr && temp->data != val) {
                temp = temp->next;
            }

            if(temp == nullptr) return;

            if (temp->next != nullptr){
                temp->next->prev = temp->prev;
            }
            temp->prev->next = temp->next;
            delete temp;
    }

        void display(){
            if (head == nullptr) {
                cout << "List empty" << endl;
                return;
            }

            Node* temp = head;
            cout << "Head <-> ";

            while (temp != nullptr) {
            cout << temp->data << " <-> ";
            temp = temp->next;
            }
            cout << "NULL" << endl;
        }

        ~DoubleLL() {
            Node* temp = head;
            while (temp != nullptr) {
                Node* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }
        }
};

int main(){
    DoubleLL DLL1;
    DLL1.insertAtFirst(10);
    DLL1.insertAtFirst(20);
    DLL1.insertAtFirst(30);
    DLL1.insertAtFirst(40);
    DLL1.insertAtFirst(50);
    DLL1.insertAtFirst(60);
    DLL1.insertAtFirst(70);
    DLL1.insertAtFirst(80);
    DLL1.display();

    DLL1.insertAtEnd(12);
    DLL1.insertAtEnd(12);
    DLL1.deleteNode(40);
    DLL1.display();
    return 0;
}