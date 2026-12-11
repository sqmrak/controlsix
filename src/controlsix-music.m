#import <Foundation/Foundation.h>
#import <MediaPlayer/MediaPlayer.h>
#import <unistd.h>
#import <errno.h>
#import <signal.h>

typedef struct {
    int magic;
    int status;
    int value;
} CSMusicMessage;

static void alarmHandler(int signal) {
    _exit(124);
}

static int readFully(int fd, void *buffer, size_t size) {
    size_t offset = 0;
    while (offset < size) {
        ssize_t count = read(fd, (char *)buffer + offset, size - offset);
        if (count < 1) {
            if (count < 0 && errno == EINTR) continue;
            return -1;
        }
        offset += count;
    }
    return 0;
}

static int writeFully(int fd, const void *buffer, size_t size) {
    size_t offset = 0;
    while (offset < size) {
        ssize_t count = write(fd, (const char *)buffer + offset, size - offset);
        if (count < 1) {
            if (count < 0 && errno == EINTR) continue;
            return -1;
        }
        offset += count;
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 2) return 64;
    const char *command = argv[1];
    int mode;
    if (strcmp(command, "--probe") == 0) {
        NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
        MPMusicPlayerController *player = [MPMusicPlayerController iPodMusicPlayer];
        if (!player) { [pool drain]; return 70; }
        printf("shuffleMode=%ld\n", (long)[player shuffleMode]);
        [pool drain];
        return 0;
    } else if (strcmp(command, "read") == 0) mode = 0;
    else if (strcmp(command, "on") == 0) mode = 1;
    else if (strcmp(command, "off") == 0) mode = 2;
    else if (strcmp(command, "play") == 0) mode = 3;
    else return 64;

    struct sigaction action;
    memset(&action, 0, sizeof(action));
    action.__sigaction_u.__sa_handler = alarmHandler;
    if (sigaction(SIGALRM, &action, NULL) != 0) return 70;
    signal(SIGPIPE, SIG_IGN);
    sigset_t mask = 0x2000;
    if (sigprocmask(SIG_BLOCK, &mask, NULL) != 0) return 70;
    alarm(4);

    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    MPMusicPlayerController *player = [MPMusicPlayerController iPodMusicPlayer];
    if (!player) { [pool drain]; return 70; }
    CSMusicMessage message;
    message.magic = 0x43535836;
    message.status = 1;
    message.value = 0;
    if (writeFully(3, &message, sizeof(message)) < 0) { [pool drain]; return 1; }
    if (readFully(3, &message, sizeof(message)) < 0) { [pool drain]; return 1; }
    if (message.magic != 0x43535836 || message.status != 2) { [pool drain]; return 1; }
    int result = 0;
    switch (mode) {
        case 0: result = (int)[player shuffleMode]; break;
        case 1: [player setShuffleMode:MPMusicShuffleModeSongs]; result = (int)[player shuffleMode]; break;
        case 2: [player setShuffleMode:MPMusicShuffleModeOff]; result = (int)[player shuffleMode]; break;
        case 3: [player play]; result = ([player playbackState] == MPMusicPlaybackStatePlaying); break;
    }
    message.magic = 0x43535836;
    message.status = 3;
    message.value = result;
    writeFully(3, &message, sizeof(message));
    [pool drain];
    return 0;
}
