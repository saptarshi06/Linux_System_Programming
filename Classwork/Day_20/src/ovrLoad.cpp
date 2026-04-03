#include <iostream>
using namespace std;

class Emp
{
    private:
        int id;
        float sal;
        string name;
    public:
        Emp(int id, float sal, string name){
            this->id = id;
            this->sal = sal;
            this->name = name;
        }

        friend ostream& operator <<(ostream &out, const Emp&e)
        {
            out<<"Name: "<<e.name<<"\nId: "<<e.id<<"\nSalary: "<<e.sal<<endl;
            return out;
        }
};

int main(){
    Emp e1(101, 10000.00, "John");
    cout<<e1;
    return 0;
}