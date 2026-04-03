#include <iostream>
#include <exception>

using namespace std;

/* Custom exception */
class DivideByZeroException : public exception{
public:
    const char* what() const noexcept override{
        return "Division by zero is not allowed";
    }
};

class Calculator{
public:
    double add(double a, double b){return a + b;}

    double sub(double a, double b){return a - b;}

    double mul(double a, double b){return a * b;}

    double div(double a, double b){
        if (b == 0)
            throw DivideByZeroException();   // throw custom exception
        return a / b;
    }
};

int main(){
    Calculator calc;

    double x, y;
    char op;

    cout << "Enter: number operator number (example: 10 / 2): ";
    cin >> x >> op >> y;

    try{
        switch (op){
            case '+':
                cout << calc.add(x, y) << endl;
                break;

            case '-':
                cout << calc.sub(x, y) << endl;
                break;

            case '*':
                cout << calc.mul(x, y) << endl;
                break;

            case '/':
                cout << calc.div(x, y) << endl;
                break;

            default:
                cout << "Invalid operator" << endl;
        }
    }
    catch (const DivideByZeroException& e){
        cout << e.what() << endl;
    }

    return 0;
}