/*
Task 9: 
Directory Operations in C++
    Develop a C program to perform directory operations:
    Use system calls to list all files and directories in the current working directory.
    Change the current working directory to "/tmp".
    Create a new directory named "testdir" within "/tmp" and set its permissions to 755.
*/

#include <iostream>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include <limits.h>

#define MAX_SIZE 1000

using namespace std;

int main() {
    DIR *dir;
    struct dirent *entry;
    char cwd[MAX_SIZE];

    // Print current working directory
    if(getcwd(cwd, sizeof(cwd))==NULL){
        perror("getcwd (before)");
        return 1;
    }

    cout<<"Current working directory: \n"<<cwd<<endl;
    // List all files and directories in current working directory
    dir = opendir(".");
    if (dir == NULL){
        perror("opendir");
        return 1;
    }

    printf("Contents of current directory are\n");
    while((entry = readdir(dir)) != NULL){
        cout<<entry->d_name<<endl;
    }
    closedir(dir);

    // Change current working directory to /tmp
    if(chdir("/tmp") != 0){
        perror("chdir");
        return 1;
    }

    // Print current working directory
    if(getcwd(cwd, sizeof(cwd))==NULL){
        perror("getcwd (after)");
        return 1;
    }
    cout<<"Changed working directory to: "<<cwd<<endl;
    umask(0);

    // Create a new directory named "testdir" with permissions 755
    if(mkdir("testdir", 0755) != 0){
        if (errno == EEXIST) {
            cout<<"Directory 'testdir' already exists.\n";
        } else {
            perror("mkdir");
            return 1;
        }
    } 
    else{
        cout<<"Directory 'testdir' created with permissions 755.\n";
    }

    struct stat st;
    if(stat("testdir", &st) == 0 && S_ISDIR(st.st_mode)){
        cout<<"Confirmed, testdir exists\n";
    }
    else{
        cout<<"Verification falied, testdir not found\n";
    }

    return 0;
}

/*
Output:

Current working directory: 
/home/student/25SUB4508_56136/Assignment/Day_25
Contents of current directory are
scripts
.
bin
src
obj
..
Changed working directory to: /tmp
Directory 'testdir' already exists.
Confirmed, testdir exists

*/