#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Producer Process: writes lines to stdout
void run_producer(void) {
    const char *messages[] = {
        "Line 1 from producer",
        "Line 2 from producer",
        "Line 3 from producer",
        NULL
    };
    for (int i = 0; messages[i]; i++) {
        printf("%s\n", messages[i]);  // goes to pipefd[1]
        fflush(stdout);
    }
    // Exiting closes stdout meaning consumer gets EOF
}

// Consumer Process: reads lines from stdin
void run_consumer(void) {
    char line[200];	// buffer to read from stdin
    int count = 0;
    while (fgets(line, sizeof line, stdin)) {
        // Strip trailing newline for display
        line[strcspn(line, "\n")] = '\0';
        printf("[consumer] received: \"%s\"\n", line);
        fflush(stdout);  // consumer's stdout still goes to terminal so flush
        count++;
    }
    printf("[consumer] done. Received %d lines.\n", count);
}

int main(void) {
    int pipefd[2];
    if (pipe(pipefd) < 0) { perror("pipe"); exit(1); }

    // Create producer child process
    pid_t producer = fork();
    if (producer < 0) { perror("fork producer"); exit(1); }

    if (producer == 0) {
        // Redirect stdout to file
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]);   // producer doesn't read
        close(pipefd[1]);   // original fd no longer needed after dup2 
        run_producer();
        exit(0);
    }

    // Create consumer child process
    pid_t consumer = fork();
    if (consumer < 0) { perror("fork consumer"); exit(1); }

    if (consumer == 0) {
        // Redirect stdin read stdin
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[1]);   // consumer doesn't write so close write end
        close(pipefd[0]);   // original fd no longer needed after dup2
        run_consumer();
        exit(0);
    }

    // Parent process most close both pipe ends
    close(pipefd[0]);
    close(pipefd[1]);

    // Wait for both children to finish
    waitpid(producer, NULL, 0);
    waitpid(consumer, NULL, 0);

    printf("[parent]  Both children finished.\n");
    return 0;
}
