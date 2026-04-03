/*
Task 8:
File Operations in C++
    Write a C program to perform the following file operations:
    Open an existing file named "data.txt." If it doesn't exist, the program should create it.
    Write the string "Hello, File Handling in C!" to the file.
    Move the file pointer to the beginning of the file and read the contents back.
    Print the contents read from the file to the console.
Close the file.
*/
#include <iostream>

using namespace std;

int main() {
    FILE *fp;
    char buffer[100];

    //Open existing file or create it if it doesn't exist
    fp = fopen("data.txt", "w+");  
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    //Write string to the file
    fputs("Hello, File Handling in C++!", fp);

    //Move file pointer to the beginning
    rewind(fp);   // same as fseek(fp, 0, SEEK_SET);

    //Read contents back
    fgets(buffer, sizeof(buffer), fp);

    //Print to console
    cout<<"File content: "<<buffer<<endl;

    //Close the file
    fclose(fp);

    return 0;
}

/*
Output:
    File content: Hello, File Handling in C++!
*/