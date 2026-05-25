#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

int main(void) {
    // Fork two children so we can demonstrate specific pid targeting
    pid_t child_a = fork();
    if (child_a < 0) { perror("fork A"); exit(1); }

    if (child_a == 0) {
        // Child A process will sleep for 2s then exit with 10 code
        sleep(2);
        printf("[child A] pid=%d exiting\n", getpid());
        exit(10);
    }

    pid_t child_b = fork();
    if (child_b < 0) { perror("fork B"); exit(1); }

    if (child_b == 0) {
        // Child B process will exit immediately
        printf("[child B] pid=%d exiting immediately\n", getpid());
        exit(20);
    }

    // Parent Process demonstrate WNOHANG polling loop on child A
    printf("[parent] Spawned child_a=%d  child_b=%d\n", child_a, child_b);

    // First, reap child B specifically
    int status;
    pid_t ret = waitpid(child_b, &status, 0);
    printf("[parent] Reaped child_b (pid=%d), exit status=%d\n",
           ret, WEXITSTATUS(status));

    // Poll child A with WNOHANG until it finishes
    printf("[parent] Polling child_a with WNOHANG...\n");
    while (1) {
        ret = waitpid(child_a, &status, WNOHANG);
        if (ret == 0) {
            printf("[parent] child_a still running, delaying...\n");
            sleep(1);   // simulate delaying to wait for Child A to exit
        } else if (ret > 0) {
            printf("[parent] child_a finished! exit status=%d\n",
                   WEXITSTATUS(status));
            break;
        } else {
            perror("waitpid");
            break;
        }
    }

    return 0;
}
