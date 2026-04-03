#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val){
        data = val; 
        next = nullptr;
    }
};

class CircularLL {
private:
    Node* head;

public:
    CircularLL(){
        head = nullptr;
    }

    void insert(int val) {
        Node* nn = new Node(val);

        if (!head) {
            head = nn;
            nn->next = head;
            return;
        }

        Node* temp = head;
        while (temp->next != head)
            temp = temp->next;

        temp->next = nn;
        nn->next = head;
    }

    void remove(int val) {
        if (!head) return;

        Node* curr = head;
        Node* prev = nullptr;

        if (head->data == val && head->next == head) {
            delete head;
            head = nullptr;
            return;
        }

        if (head->data == val) {
            Node* last = head;
            while (last->next != head)
                last = last->next;

            last->next = head->next;
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        prev = head;
        curr = head->next;
        while (curr != head) {
            if (curr->data == val) {
                prev->next = curr->next;
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    void display() {
        if (!head) {
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;
        do {
            cout << temp->data << " -> ";
            temp = temp->next;
        } while (temp != head);

        cout << "(back to head)\n";
    }
};

int main() {
    CircularLL cll;

    cll.insert(10);
    cll.insert(20);
    cll.insert(30);
    cll.display();

    cll.remove(20);
    cll.display();

    cll.insert(40);
    cll.display();

    cll.remove(10);
    cll.display();

    return 0;
}