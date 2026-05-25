#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }

    if (pid == 0) {
        // Child Process
        printf("[child]  pid=%d  parent_pid=%d\n", getpid(), getppid());
        printf("[child]  Calling wait() – I have no children ...\n");

        int status;
        pid_t ret = wait(&status); // wait for child process
        // Expected: ret == -1, errno == ECHILD
        printf("[child]  wait() returned %d, errno: %s\n",
               ret, strerror(errno));
        exit(44);   // exit w/ 44
    } else {
        // Parent Process
        int status;
        pid_t ret = wait(&status);

        printf("[parent] wait() returned child pid = %d\n", ret);

        if (WIFEXITED(status)) // check if exit normally with 44 code
            printf("[parent] Child exited normally with status %d\n",
                   WEXITSTATUS(status));

        if (WIFSIGNALED(status)) // child was killed
            printf("[parent] Child killed by signal %d\n",
                   WTERMSIG(status));
    }

    return 0;
}
