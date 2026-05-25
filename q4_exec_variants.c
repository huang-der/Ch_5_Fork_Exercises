#define _GNU_SOURCE   // needed for execvpe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid;

    // Args and env used by the array-based variants (execv, execvp, execvpe)
    char *args[] = { "ls", "/tmp", NULL };
    char *envp[] = { "HOME=/tmp", "PATH=/bin:/usr/bin", NULL };

    // execl: uses full path | variadic args | inherits parent's env
    printf("\n--- execl ---\n");
    pid = fork();
    if (pid == 0) {
        execl("/bin/ls", "ls", "/tmp", NULL);
        perror("execl failed");
        exit(1);
    }
    wait(NULL);

    // execlp: searches PATH | variadic args | inherits parent's env
    printf("\n--- execlp ---\n");
    pid = fork();
    if (pid == 0) {
        execlp("ls", "ls", "/tmp", NULL);   // no need for full path
        perror("execlp failed");
        exit(1);
    }
    wait(NULL);

    // execle:  full path | variadic args | explicit env
    printf("\n--- execle ---\n");
    pid = fork();
    if (pid == 0) {
        execle("/bin/ls", "ls", "/tmp", NULL, envp);
        perror("execle failed");
        exit(1);
    }
    wait(NULL);

    // execv:  full path | args array | inherits parent's env
    printf("\n--- execv ---\n");
    pid = fork();
    if (pid == 0) {
        execv("/bin/ls", args);
        perror("execv failed");
        exit(1);
    }
    wait(NULL);

    // execvp:  searches PATH | args array | inherits parent's env
    printf("\n--- execvp ---\n");
    pid = fork();
    if (pid == 0) {
        execvp("ls", args);
        perror("execvp failed");
        exit(1);
    }
    wait(NULL);

    // execvpe:  searches PATH | args array | explicit env (GNU/Linux)
    printf("\n--- execvpe ---\n");
    pid = fork();
    if (pid == 0) {
        execvpe("ls", args, envp);
        perror("execvpe failed");
        exit(1);
    }
    wait(NULL);

    return 0;
}