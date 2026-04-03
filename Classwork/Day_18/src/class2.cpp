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

        //------- constructors ------
        //Non-parameterized constructor
        Student(){
            cout<<"Object created"<<endl;
            //default values
            name = "No Name entered";
            id = "no_id";
            phone = 99999;
            gender = '-';
        }
        //Parameterized constructor
        Student(string, string, char, int);
        //Copy constructor
        Student(Student &);
        
        //To access private properties using getters and setters
        //Setters
        void setValues();
        void display();
        int setName(string);
        void setArgs(string, string, char, int);
        void setPhone(int);
        void setGen(char);

        //Getters
        char checkGen();

        //Destructors
        ~Student(){
            cout<<"Destructors got invoked"<<endl;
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

//Using scope resolution parameter for parametarized constructor
Student::Student(string new_name, string new_id, char new_gen, int new_phone){
    cout<<"-- Parameterized Constructor --"<<endl;
    name = new_name;
    id = new_id;
    gender = new_gen;
    phone = new_phone;
}

//Using scope resolution parameter for copy constructor
Student::Student(Student &other){
    cout<<"-- Copy constructor --"<<endl;
    name = other.name;
    id = other.id;
    gender = other.gender;
    phone = other.phone;
}

int main(){

    cout<<endl;
    cout<<"-- s1 & s2 --"<<endl;
    Student s1, s2;
    s1.setArgs("Dbj", "ST_01", 'M', 8967);
    s1.display();
    s2.display();
    cout<<endl;

    cout<<"-- s3 --"<<endl;
    Student s3 = s1;
    s3.display();
    cout<<endl;

    cout<<"-- s4 --"<<endl;

    //Default copy constructor - if we are not explicitly declaring copy constructor
    Student s4(s1);
    s4.display();
    cout<<endl;

    //Parameterized constructors
    cout<<"-- s5 --"<<endl;
    Student s5("Wqa", "ST_02", 'M', 97564);
    s5.display();
    cout<<endl;

    return 0;
}