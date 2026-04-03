#include <iostream>
#include <string>
#include <memory>

using namespace std;

/* Shared pointer */

void changeValuesPtr(shared_ptr<int> ptr1){
    *ptr1 = 300;
    cout<<"Changed Values pointer: "<<*ptr1<<endl;
} 

int main(){
    shared_ptr<int> ptr1 = make_shared<int>(200);
    shared_ptr<int> ptr2;

    cout<<"Value of object: "<<*ptr1<<endl;
    cout<<"count of ptrs: "<<ptr1.use_count()<<endl;

    ptr2 = ptr1;
    cout<<"Value of object: "<<*ptr1<<endl;
    cout<<"count of ptrs: "<<ptr1.use_count()<<endl;

    changeValuesPtr(ptr1);
    cout<<"count of ptrs: "<<ptr2.use_count()<<endl;
    return 0;
}