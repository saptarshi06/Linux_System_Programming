#include <iostream>
using namespace std;

class Student{
    protected:
        int course_ID;
        string sem;
    private:
        char gender;
        int phone;
        string id;
        string name;
        string address;
        string dob;
    public:
    //to access private properties using getters and setters
        //setters
        void setValues();
        void display();
        int setName(string);
        void setArgs(string, string, char, int);
        void setPhone(int);
        void setGen(char);

        //getters
        char checkGen();

        //constructors
        //non-parametarized constructor
        Student(){
            cout<<"Object created"<<endl;
            //default values
            name = "No Name entered";
            id = "no_id";
            phone = 99999;
            gender = '-';
        }
};

//using scope resolution operator
void Student::setValues(){
    cout<<"Enter--"<<endl;
    cout<<"Name: ";
    cin>>name;

    cout<<"Gender (M/F/O): ";
    cin>>gender;

    cout<<"Phone number: ";
    cin>>phone;

    cout<<"Entry submitted"<<endl;
    cout<<endl;
    
}

void Student::display(){
   cout<<"--- Entered details are ---"<<endl;
   cout<<name<<endl;
   cout<<gender<<endl;
   cout<<phone<<endl;
}

int Student::setName(string new_name){
    name = new_name;
    return EXIT_SUCCESS;
}

void Student::setArgs(string new_name, string new_id, char new_gen, int new_phone){
    name = new_name;
    id = new_id;
    gender = new_gen;
    phone = new_phone;

    //return EXIT_SUCCESS;
}

void Student::setPhone(int new_phone){
    phone = new_phone;
    //return EXIT_success;
}

char Student::checkGen(){
    return gender;
}

void Student::setGen(char new_gen){
    gender = new_gen;
    //return EXIT_SUCCESS;
}

int main(){
    Student s1, s2, s3;
    s1.setValues();
    s2.setValues();

    s1.display();
    s2.display();

    //changing s2 values
    cout<<"Changed values of s2"<<endl;
    s2.setArgs("Abc", "std01", 'F', 98563);
    s2.display();

    //s3.setValues();
    s3.display();

    char gen = s3.checkGen();
    if(gen == 'M'){
        cout<<"Changed gender"<<endl;
        s3.setGen('F');
        s3.display();
    }

    
    return 0;
}
