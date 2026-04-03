#include <iostream>
using namespace std;

class Number
{
    int value;
    public:
        Number(int v=0): value(v){}
        void display(){
            cout<<value<<endl;
        }
        //Operator overloading
        Number operator + (Number other)
        {
            /*Same thing as mentioned below using cnstr*/
            // int val = value + other.value;
            // Number nn(val);
            // return val;

            // Returning a default copy constructor
            return Number(value + other.value);
        }

        Number operator - (Number other)
        {
            /*Same thing as mentioned below using cnstr*/
            // int val = value - other.value;
            // Number nn(val);
            // return val;
            
            // Returning a default copy constructor
            return Number(value - other.value);
        }
};

int main(){
    Number n1(10), n2(20);

    /* This operation can not be performed
        not possible to add two objects
        without operator overloading*
    */
    Number n3 = n1 + n2;
    Number n4 = n1 - n2;
    n3.display();
    n4.display();
    return 0;
}
