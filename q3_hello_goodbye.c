#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    // create pipe array
    int pipefd[2];
    if (pipe(pipefd) < 0) { perror("pipe"); exit(1); }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }

    if (pid == 0) {
        // Child process
        close(pipefd[0]);           // dont need read end
        printf("hello\n");
        fflush(stdout);		    // clear buffer, so parent wont print hello again
        close(pipefd[1]);           // signal parent by closing write end
        exit(0);
    } else {
        // Parent process
        close(pipefd[1]);           // don't need write end
        char dummy;
        read(pipefd[0], &dummy, 1); // blocks until child closes write end
        close(pipefd[0]);
        printf("goodbye\n");
    }

    return 0;
}
