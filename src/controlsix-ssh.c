#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <arpa/inet.h>

extern char **environ;

static int run(const char *path, char *const argv[]) {
    posix_spawn_file_actions_t actions;
    posix_spawn_file_actions_init(&actions);
    posix_spawn_file_actions_addopen(&actions, 1, "/dev/null", O_WRONLY, 0);
    posix_spawn_file_actions_addopen(&actions, 2, "/dev/null", O_WRONLY, 0);
    pid_t pid = 0;
    int spawned = posix_spawn(&pid, path, &actions, NULL, argv, environ);
    posix_spawn_file_actions_destroy(&actions);
    if (spawned == 0 && pid > 0) {
        int status = 0;
        waitpid(pid, &status, 0);
        return status;
    }
    return spawned;
}

static int sshRunning(void) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return 0;
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(22);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    int result = connect(fd, (struct sockaddr *)&address, sizeof(address));
    close(fd);
    return result == 0;
}

int main(int argc, char **argv) {
    if (argc != 2 || access("/Library/LaunchDaemons/com.openssh.sshd.plist", R_OK) != 0) return 2;
    setgid(0);
    setuid(0);
    int enable;
    if (strcmp(argv[1], "status") == 0) return sshRunning() ^ 1;
    if (strcmp(argv[1], "toggle") == 0) enable = sshRunning() ^ 1;
    else if (strcmp(argv[1], "enable") == 0) enable = 1;
    else if (strcmp(argv[1], "disable") == 0) enable = 0;
    else return 2;

    char *launchctl[] = {"/bin/launchctl", enable ? "load" : "unload", "-w",
                         "/Library/LaunchDaemons/com.openssh.sshd.plist", NULL};
    run("/bin/launchctl", launchctl);
    if (enable) {
        char *sshd[] = {"/usr/sbin/sshd", NULL};
        run("/usr/sbin/sshd", sshd);
    } else {
        char *killall[] = {"/usr/bin/killall", "sshd", NULL};
        run("/usr/bin/killall", killall);
    }
    usleep(250000);
    if (sshRunning() != enable) return 2;
    int fd = open("/var/tmp/controlsix-ssh-state", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return 2;
    char state = enable ? '1' : '0';
    ssize_t written = write(fd, &state, 1);
    close(fd);
    if (written != 1) return 2;
    return enable ^ 1;
}
