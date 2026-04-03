/*
Task 10: 
Process Creation and Management in C++
Write a C program that demonstrates process creation and management:
    Use fork() to create a child process.
    In the child process, execute an external program (e.g., ls command) using execvp().
    In the parent process, wait for the child process to complete and print a message indicating the child’s termination.
*/

#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

using namespace std;

int main() {
    // Create a new process
    pid_t pid = fork();

    // fork() return values:
    //  < 0  -> error occurred while creating process
    //  = 0  -> this is the child process
    //  > 0  -> this is the parent process (value = child's PID)
    if (pid < 0) {
        perror("fork failed");   // Print system error message
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        // Child process block
        cout << "Child: Executing ls command..." << endl;

	printf("Child is executing ls command..\n");
        // Argument list for execvp()
        char *args[] = {
            const_cast<char *>("ls"),
            const_cast<char *>("-l"),
            nullptr
        };

        // Replace current child process image with /bin/ls
        execvp(args[0], args);

        // This line executes ONLY if execvp() fails
        perror("execvp failed");
        return EXIT_FAILURE;
    } 
    else {
        // Parent process block
        int status;

        // waitpid() blocks parent until child terminates
        // 'status' is filled by the kernel with termination info
        waitpid(pid, &status, 0);

        // Child exited normally via return or exit()
        if (WIFEXITED(status)){
            //WEXITSTATUS(status) extracts the actual exit code of the child.
            cout << "Parent: Child exited normally with status "<< WEXITSTATUS(status) << endl;
        } 
        // Child was killed by a signal
        else if (WIFSIGNALED(status)){
            //WIFSIGNALED(status) returns the signal number that killed the child.
            cout << "Parent: Child was terminated by signal "<< WTERMSIG(status) << endl;
        } 
        else {
            // Any other abnormal termination (rare cases)
            cout << "Parent: Child terminated abnormally" << endl;
        }
    }
    return 0;
}

/*
Output:
Child: Executing ls command...
Child is executing ls command..
total 16
drwxrwxr-x 2 student student 4096 Jan 21 17:36 bin
drwxrwxr-x 2 student student 4096 Jan 21 17:36 obj
drwxrwxr-x 2 student student 4096 Jan  3 10:34 scripts
drwxrwxr-x 2 student student 4096 Jan 21 10:29 src
Parent: Child exited normally with status 0
*/
