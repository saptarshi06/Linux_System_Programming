#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <errno.h>
#include <string.h>

#define SYS_reverse_string 451
#define MAX_LEN 256

int main()
{
    char *input = NULL;
    char *output = NULL;
    long ret;

    // Allocate memory for input and output
    input = (char *)malloc(MAX_LEN);
    output = (char *)malloc(MAX_LEN);

    if (input == NULL || output == NULL)
    {
        perror("malloc");
        free(input);
        free(output);
        return 1;
    }

    // Take input from user
    printf("Enter a string: ");
    if (fgets(input, MAX_LEN, stdin) == NULL)
    {
        perror("fgets");
        free(input);
        free(output);
        return 1;
    }

    // Remove trailing newline
    input[strcspn(input, "\n")] = '\0';

    // Invoke custom system call
    ret = syscall(SYS_reverse_string, input, output);

    // Error handling for syscall
    if (ret < 0)
    {
        perror("syscall reverse_string");
        free(input);
        free(output);
        return 1;
    }

    // Print result
    printf("Reversed string: %s\n", output);

    // Free allocated memory
    free(input);
    free(output);

    return 0;
}