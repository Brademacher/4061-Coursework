#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    // TODO Fork a child process to run the command "cat sample.txt"
    // The parent should wait and print out the child's exit code

    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        return 1;
    } else if (pid == 0) {
        execlp("cat", "cat", "sample.txt", (char *) NULL);
        perror("execlp failed");
        exit(1);
    } else {
        int stat;

        if (waitpid(pid, &stat, 0) == -1) {
            perror("waitpid failed");
            return 1;
        }

        if (WIFEXITED(stat)) {
            printf("Child exited with status %d\n", WEXITSTATUS(stat));
        } else if (WIFSIGNALED(stat)) {
            printf("Child terminated by signal %d\n", WTERMSIG(stat));
        }
        return 0;
    }
}
