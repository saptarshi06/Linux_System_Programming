/* 

Process log files using multiple processes
Communicate results using IPC
Handle signals for clean shutdown

Input directory path in CLI
Scan directory and find all files with .log extensions
for each log file
    fork()
    open log file
        count no of lines & no of characters
    send file name, line count, char count to parent
receive all data through pipes
signal handling for child ctrl+c - all child processes _exit()

Do everything in POSIX

1.Inline comment explaining why system calls are arequired for 
file and peocess operation
2. Role of user space and kernel space in executing this operation

*/

#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include <dirent.h>
#include <sys/stat.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

using namespace std;

volatile sig_atomic_t sigint_received = 0;
vector<pid_t> child_pid;
vector<int> pipe_fd;

void sigint_handler(int signum){
    sigint_received = 1;
    cout<<"Terminating all child processes"<<endl;
    for(pid_t pid: child_pid){
        kill(pid,SIGTERM);   
    }
    // _exit(0);
}

bool read_permission(const string &filepath){
    return (access(filepath.c_str(), R_OK)==0);
}

int main(int argc, char* argv[]){
    if(argc != 2){
        cerr<<"Usage: "<<argv[0]<<" <directory_path"<<endl;
        return 1;
    }

    string dir_path = argv[1];
    DIR *dir = opendir(dir_path.c_str());
    if(!dir){
        cerr<<"Failed to open directory"<<endl;
        return 1;
    }

    struct dirent *entry;
    vector<string> log_files;
    
    while((entry = readdir(dir)) != nullptr){
        string filename = entry->d_name;
        if(filename.size() > 4 && filename.substr(filename.size() - 4) == ".log"){
            log_files.emplace_back(filename);
        }
    }
    closedir(dir);

    int file_processed = 0;
    for(string &log_file: log_files){
        string path = dir_path + "/" + log_file;

        if(!read_permission(path)){
            //cerr<<"No read permission for this file"<<endl;
            continue;
        }

        struct stat file_stat;
        if(stat(path.c_str(), &file_stat)<0){
            continue;
        }

        cout<<"File: "<<log_file<<endl;
        cout<<"Owner UID: "<<file_stat.st_uid<<endl;
        cout<<"Size: "<<file_stat.st_size<<" Bytes"<<endl;

        int pipefd[2];
        if(pipe(pipefd) == -1){continue;}

        pid_t pid = fork();
        if(pid < 0){
            cerr<<"Fork failed"<<endl;
            continue;
        }

        if(pid == 0){
            close(pipefd[0]);
            int fd = open(path.c_str(), O_RDONLY);
            if(fd<0){_exit(1);}

            char buffer[1024];
            ssize_t bytes_read;
            int line_count = 0;
            int char_count = 0;

            while((bytes_read = read(fd,buffer,sizeof(buffer)))>0){
                for(ssize_t i = 1; i<bytes_read; i++){
                    char_count++;
                    if(buffer[i] == '\n'){line_count++;}
                }
            }
            close(fd);

            string msg = log_file + " " + to_string(line_count) + " " + to_string(char_count);
            write(pipefd[1], msg.c_str(),msg.size());
            close(pipefd[1]);
            _exit(0);
        }
        else{
            close(pipefd[1]);
            pipe_fd.emplace_back(pipefd[0]);
            child_pid.emplace_back(pid);
            file_processed++;
        }
    }

    for(int fd: pipe_fd){
        char buffer[1024] = {'\0'};
        ssize_t n = read(fd, buffer, sizeof(buffer)-1);
        if(n > 0){
            buffer[n] = '\0';
            string filename;
            int line, charc;
            sscanf(buffer, "%s %d %d", &filename[0], &line, &charc);
            cout<<"Lines: "<<line<<endl;
            cout<<"Characters: "<<charc<<endl;
        }
        close(fd);
    }
    for(pid_t pid: child_pid){
        waitpid(pid, nullptr, 0);
    }

    cout<<"Summary: "<<endl;
    cout<<"Total log files parsed: "<<file_processed<<endl;

    if(sigint_received){cout<<"All child process closed"<<endl;}

    return 0;
}
/*
System calls are required for file and process operations because direct access to hardware resources is restricted by Kernel
space. System calls acts as a controlled gateway between user space and kernel space, allowing to request services from user
space.

*/

/*

Input:
./dir ../56136_SaptarshiChattaraj/

Output:
File: sysCallNecessity.log
Owner UID: 1000
Size: 258 Bytes
Lines: 3
Characters: 257
Summary: 
Total log files parsed: 1

*/