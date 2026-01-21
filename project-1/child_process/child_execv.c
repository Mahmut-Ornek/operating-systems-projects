#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();
    if (pid == 0){//Child Process
        char *args[] = {"./main", NULL};
        execv(args[0], args);
    } else { // Parent Process
        wait(NULL);
        printf("Child process finished execution.\n");
    }
    return 0;
}