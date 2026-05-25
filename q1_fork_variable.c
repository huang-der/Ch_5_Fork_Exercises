#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    int x = 100; // initial value, can be any
    printf("[parent] Before fork: x = %d  (pid=%d)\n", x, getpid());

    pid_t pid = fork(); // fork child

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // Child Process
        printf("[child]  After  fork: x = %d  (pid=%d)\n", x, getpid());
        x = 200;
        printf("[child]  After write: x = %d\n", x);
    } else {
        // Parent Process
        printf("[parent] After  fork: x = %d  (pid=%d)\n", x, getpid());
        x = 300;
        printf("[parent] After write: x = %d\n", x);
    }

    return 0;
}
