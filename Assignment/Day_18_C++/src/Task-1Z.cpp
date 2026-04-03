/*
Task 1Z: Implement a Basic Class
Objective: Create a Car class with basic attributes.
Steps:
Define a Car class with private members: make, model, and year.
Write public member functions to set and get these values.
*/
#include <iostream>
using namespace std;

class Car{
    private:
        int mfgYear;
        string make;
        string model;
    
    public:
        //Getter member functions
        int get_mfgYear(){
            return mfgYear;
        }
        string get_make(){
            return make;
        }
        string get_model(){
            return model;
        }

        //Setter member function
        void setArgs(int mfgyear, string make, string model){
            this->mfgYear = mfgyear;
            this->make = make;
            this->model = model;
        }

        //Display function to get informations as output
        int display(){
            cout << "Manufacturing company: " << make << endl;
            cout << "Model name: "<< model << endl;
            cout << "Manufacturing year: " << mfgYear << endl;
            return EXIT_SUCCESS;
        }
};

/*
//Using scope resolution operator(::)
string Car::get_make(){
    return make;
}

string Car::get_model(){
    return model;
}

int Car::get_mfgYear(){
    return mfgYear;
}
*/

int main(){
    Car c1;
    c1.setArgs(1969, "Ford", "Mustang");

    int mfgYear = c1.get_mfgYear();
    string make = c1.get_make();
    string model = c1.get_model();

    cout << "Manufacturing company: " << make <<endl;
    cout << "Model name: "<< model << endl;
    cout << "Manufacturing year: " << mfgYear << endl;

    return EXIT_SUCCESS;
}

/*
Output:
Manufacturing company: Ford
Model name: Mustang
Manufacturing year: 1969
*/