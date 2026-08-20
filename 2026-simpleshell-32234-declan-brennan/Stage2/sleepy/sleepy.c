#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>

void sighandler(int signum)
{
    printf("Received signal %d\n", signum);
    fflush(stdout);
}

int main(int argc, char **argv)
{
    int n, i;
    unsigned int unslept;

    if (argc != 2) {
        printf("Usage: sleepy n\n");
        return 1;
    }

    signal(SIGINT, sighandler);

    n = atoi(argv[1]);

    for (i = 0; i < n; i++) {
        unslept = sleep(5);
        printf("process=%d\n", (int)getpid());
        printf("unslept=%u\n", unslept);
        fflush(stdout);
    }

    return 0;
}
