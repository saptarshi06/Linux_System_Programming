#include <iostream>
using namespace std;

// ./bin/calc + 10 20
int main(int argc, char *argv[]){
    
    int val1, val2;
    char op;
    if(argc != 4){
        cout<<"Application arguments works in the following way: "<<endl;
        cout<<"./bin/calc operand val1 val2"<<endl;
    }

    //second input is argument
    op = argv[1][0]; //argv[1] = '+' or '-' or '/' or '*' or 'x'
    val1 = atoi(argv[2]);
    val2 = atoi(argv[3]);

    switch(op){
        case '+':
            cout<<"Addition of "<<val1<<" and "<<val2<<" is "<<(val1+val2)<<endl;
            break;
        case '-':
            cout<<"Substraction of "<<val1<<" and "<<val2<<" is "<<(val1-val2)<<endl;
            break;
        case '/':
        //case '//': operand is of character type
            cout<<"Divition of "<<val1<<" and "<<val2<<" is "<<(val1/val2)<<endl;
            break;
        case 'x':
        case '*':
            cout<<"Multiplication of "<<val1<<" and "<<val2<<" is "<<(val1*val2)<<endl;
            break;
        default:
            cout<<"Enter correct "<<endl;
            break;
    }
    return 0;
}