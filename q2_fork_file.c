#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(void) {
    // Open / Create file for writing
    int fd = open("shared_output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    printf("Opened file, fd = %d\n", fd);

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }

    if (pid == 0) {
        // Child process writes 5 lines
        for (int i = 0; i < 5; i++) {
            char buf[64]; // Create buffer for writing to file
            int n = snprintf(buf, sizeof buf, "child  write #%d\n", i); // does formatting job into stack buffer
	    write(fd, buf, n);
        }
        close(fd);
        exit(0);
    } else {
        // Parent process writes another 5 lines
        for (int i = 0; i < 5; i++) {
            char buf[64];
            int n = snprintf(buf, sizeof buf, "parent write #%d\n", i);
	    write(fd, buf, n);
        }
        close(fd);

        // Print what the file actually contains
        printf("\n--- contents of shared_output.txt ---\n");
        char cmd[] = "cat shared_output.txt";
        system(cmd);
    }

    return 0;
}
