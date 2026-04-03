#include <iostream>
#include <string>
#include <memory>

using namespace std;

/* Unique pointer */

void changeValues(int *ptr4){
    *ptr4 = 300;
}

unique_ptr<int> changeValuesPtr(unique_ptr<int> ptr2){
    *ptr2 = 300;
    return (move(ptr2));
} 

int main(){
    unique_ptr<int> ptr1 = make_unique<int>(200);
    cout<<"Value: "<<*ptr1<<endl;

    //move() is used to transfer ownership to another variable
    //unique_ptr<int> ptr2 = move(ptr1);

    /*
    Changes ownership from ptr1 to ptr2 in the function
    then while returning back from the function change
    the ownership from ptr2 back to ptr1
    */
    ptr1 = changeValuesPtr(move(ptr1));

    //cout<<"Value: "<<*ptr2<<endl;
    cout<<"Value: "<<*ptr1<<endl;

    int *ptr3 = new int(200);
    int *ptr4 = ptr3;

    cout<<"Value: "<<*ptr3<<endl;
    cout<<"Value: "<<*ptr4<<endl;

    *ptr4 = 300;
    cout<<"Value: "<<*ptr3<<endl;
    cout<<"Value: "<<*ptr4<<endl;

    return 0;
}
