/*
    Write a program in C++, that stores 1-5 employee data [employee class{str name, int id}]. store them in a binary format, don't use fprintf, use write and fwrite. Read the contents from the file and print, Use string and array of characters
*/

#include <iostream>
#include <cstdio>    // fopen, fwrite, fread, fclose
#include <cstring>   //strcpy
#include <unistd.h>  //write, read, close
#include <fcntl.h>   //open

using namespace std;

class Employee{
public:
    char name[50];
    int id;
};

int main(){

    int n;
    cout<<"Enter no of employees: ";
    cin>>n;
    cin.ignore();

    Employee *emp = new Employee[n];
    string temp;

    for(int i=0; i<n; i++){
        cout<<"Enter "<<i+1<<" employee name :";
        //cin>>temp;
        getline(cin,temp);
        strcpy(emp[i].name,temp.c_str());

        cout<<"Enter "<<i+1<<" employee id :";
        cin >>emp[i].id;
        cin.ignore();
    }

    FILE *fp = fopen("employee_fwrite.bin","wb");
    // Race condition can be checked- if file can be opened or not

    //Write operation
    fwrite(emp, sizeof(Employee), n, fp);
    fclose(fp);

    //Read operation
    FILE *fr = fopen("employee_fwrite.bin", "rb");
    // Race condition can be checked- if file can be opened or not
    
    Employee readEmp;
    cout<<endl;
    while(fread(&readEmp, sizeof(Employee), 1, fr)){
        cout<<"Name: "<<readEmp.name;
        cout<<", ID: "<<readEmp.id<<endl;
    }

    fclose(fr);

    return 0;

}

/*
Output:

Enter no of employees: 3
Enter 1 employee name :Saptarshi Chattaraj
Enter 1 employee id :101
Enter 2 employee name :Writesh Pande
Enter 2 employee id :102
Enter 3 employee name :Shrestha Ganguly
Enter 3 employee id :103

Name: Saptarshi Chattaraj, ID: 101
Name: Writesh Pande, ID: 102
Name: Shrestha Ganguly, ID: 103

*/
