#include <iostream>
using namespace std;

class Node{
    public:
        int data;
        Node *next;
        //constructor
        Node(int value): data(value), next(nullptr) {}
};

class Queue{
    private:
        Node *front;
        Node *rear;
    public:
        // Constructor
        Queue(): front(nullptr), rear(nullptr) {}

        // Method
        void enqueue(int val){
            Node *nn = new Node(val);
            if(rear == nullptr){
                front = rear = nn;
                return;
            }
            rear->next = nn;
            rear = nn;
        }

        void dequeue(){
            if(front == nullptr){
                cout << "Queue is empty" <<endl;
                return;
            }
            Node *temp = front;
            cout << "Dequeued: " << temp->data <<endl;
            front = front->next;
            delete temp;
            if (front == nullptr)
            rear = NULL;
        }

        void display(){
            if(front == nullptr){
                cout << "Queue empty" <<endl;
                return;
            }
            Node *temp = front;
            cout << "Front->";
            while (temp != nullptr){
                cout << temp->data <<"->";
                temp = temp->next;
            }
            cout << "NULL";
            cout << endl;
            return;
        }

        // ~Queue() {
        //     while (front != nullptr) {
        //         dequeue();
        //     }
        // }
};

int main(){
    Queue q1;
    q1.enqueue(14);
    q1.enqueue(10);
    q1.enqueue(20);
    q1.enqueue(45);
    q1.enqueue(16);

    q1.display();

    q1.dequeue();
    q1.display();

    return 0;
}
