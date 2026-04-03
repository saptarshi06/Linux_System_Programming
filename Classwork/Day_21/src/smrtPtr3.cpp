#include <iostream>
#include <memory>
using namespace std;

int main(){
    shared_ptr<int> ptr1 = make_shared<int>(300);
    cout << "ptr1 value: " << *ptr1 << endl;
    cout << "Reference count: " << ptr1.use_count() << endl;

    shared_ptr<int> ptr2 = ptr1; // Both can access the object
    cout << "\nAfter sharing:" << endl;
    cout << "ptr1 value: " << *ptr1 << endl;
    cout << "ptr2 value: " << *ptr2 << endl;
    cout << "Reference count: " << ptr1.use_count() << endl;
    return 0;
}