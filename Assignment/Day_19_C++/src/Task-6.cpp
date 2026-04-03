/*
Task 6: File I/O Operations
Objective: Perform basic file input and output operations.
Steps:
• Write a function to create a text file and write a few lines.
• Read the contents of the file and print them to the console.
*/

#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

int main(){
    ofstream o_fp;
    ifstream i_fp;
    char data[100];

    o_fp.open("test.txt", ios::out | ios::trunc);
    cin.getline(data, 100);
    o_fp<<data<<endl;

    o_fp.close();

    memset(data, '\0', 100);
    i_fp.open("test.txt", ios::in);
    //i_fp >> data
    i_fp.getline(data,100); 
    cout<<endl<<"Entered text"<<endl;
    cout<<data<<endl;
    i_fp.close();

    return EXIT_SUCCESS;
}

/*
Output:
Hi there, this is a sample file operation

Entered text
Hi there, this is a sample file operation
*/