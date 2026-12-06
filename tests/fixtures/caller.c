/* An executable with a non-shell name that nevertheless accepts -c.
 * Unlike a copy of /bin/sh or /bin/bash, this is not a signed system binary
 * or a launcher that replaces itself before Bless can see its parent path.
 */
#include <errno.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 3)
        return 2;

    if (strcmp(argv[1], "-c") == 0) {
        execl("/bin/sh", "sh", "-c", argv[2], (char *)0);
        return 127;
    }

    /* Start Bless without replacing this process, so it sees us as parent. */
    pid_t child = fork();
    if (child == 0) {
        execl(argv[1], argv[1], argv[2], (char *)0);
        _exit(127);
    }
    if (child < 0)
        return 1;

    int status;
    while (waitpid(child, &status, 0) < 0) {
        if (errno != EINTR)
            return 1;
    }
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
