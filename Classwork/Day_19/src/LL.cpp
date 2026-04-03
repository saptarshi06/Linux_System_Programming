#include <iostream>
#include <string>

using namespace std;

class Node{
    public:
        int data;
        Node *next;
        Node(int v){this->data = v; next = nullptr;}
};

class LList{
    private:
        Node *head;
    public:
        LList(){
            head = nullptr;
        }

        void insertBegin(int v){
            Node *nn = new Node(v);
            nn->next = head;
            head = nn;
        }

        void insertEnd(int v){
            Node *nn = new Node(v);
            if(head == nullptr){         // check if head is empty
                head = nn;
                return;
            }
            Node *temp = head;
            while(temp->next != nullptr){ //traverse till last
                temp = temp->next;
            }
            temp->next = nn; //set last node
            }

        void deleteNode(int v){
            if(head == nullptr){     //if list empty
                cout<<"Empty list"<<endl;
                return;
            }
            if(head->data == v){     // if head has the target value
                Node *temp = head;  // to be deleted
                head = head->next;
                delete temp;
                return;
            }
            Node *curr = head;       //
            Node *prev = nullptr;
            while(curr != nullptr && curr->data != v){
                prev = curr;
                curr = curr->next;
            }
            if(curr == nullptr){
                cout<<v<<" value not found"<<endl;
            }
            prev->next = curr->next;
            delete curr;
        }

        bool search(int v){
            Node *temp = head;
            while(temp->next != nullptr){
                if(temp->data == v){
                    return true;
                }
                temp = temp->next;
            }
            delete temp;
            return false;
        }

        void display(){
        if(head == nullptr){
            cout<<"\nEmpty List\n";
            return;
        }
        Node *temp = head;
        while(temp != nullptr){
            cout<<temp->data<<"->";
            temp = temp->next;
        }
        cout<<"nullptr\n";
    }

    ~LList(){
        Node *temp;
        while(head != nullptr){
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};


int main()
{
    LList l;
    l.insertEnd(10);
    l.insertEnd(20);
    l.insertEnd(30);
    l.insertBegin(40);

    l.display();

    l.deleteNode(20);
    l.display();

    if(l.search(10)==false)
        cout<<"\nValue not found"<<endl;
    else
        cout<<"Value found in the list"<<endl;

    return 0;
    
}