#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }

    if (pid == 0) {
        // Child process
        printf("[child]  Before close: this should appear\n");
        fflush(stdout);		// clean up stdout buffer

        close(STDOUT_FILENO);   // fd 1 is now invalid

        // printf() will try write(), string goes nowhere)
        int rc = printf("[child]  After close: you won't see this\n");
        int fe = fflush(stdout);

        //Write the diagnostic to stderr (fd 2) which is still open.
        fprintf(stderr,
                "[child]  printf() returned %d; fflush() returned %d; errno=%s\n",
                rc, fe, strerror(errno));
        exit(0);
    } else {
        wait(NULL); // wait for child to finish
        printf("[parent] Parent stdout works fine (fd 1 never closed here)\n");
    }

    return 0;
}
