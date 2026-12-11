#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
#import <notify.h>
#import <sys/socket.h>
#import <sys/un.h>
#import <sys/file.h>
#import <unistd.h>
#import <fcntl.h>
#import <signal.h>

static int shouldStop;

static void terminateHandler(int signal) {
    shouldStop = 1;
}

static unsigned long long readIndex(void) {
    int fd = open("/var/mobile/Media/ControlSixVoice/.last-indexed", O_RDONLY);
    if (fd < 0) return 0;
    char buffer[32];
    memset(buffer, 0, sizeof(buffer));
    ssize_t count = read(fd, buffer, 31);
    close(fd);
    return count > 0 ? strtoull(buffer, NULL, 10) : 0;
}

static void writeIndex(unsigned long long index) {
    int fd = open("/var/mobile/Media/ControlSixVoice/.last-indexed", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return;
    char buffer[32];
    int length = snprintf(buffer, sizeof(buffer), "%llu", index);
    write(fd, buffer, length);
    close(fd);
}

static int record(void) {
    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    NSFileManager *manager = [NSFileManager defaultManager];
    [manager createDirectoryAtPath:@"/var/mobile/Media/ControlSixVoice" withIntermediateDirectories:YES attributes:nil error:NULL];
    chmod("/var/mobile/Media/ControlSixVoice", 0700);

    int lock = open("/var/mobile/Media/ControlSixVoice/.starter.lock", O_CREAT | O_RDWR, 0600);
    if (lock < 0) { [pool drain]; return 73; }
    if (flock(lock, LOCK_EX | LOCK_NB) != 0) { close(lock); [pool drain]; return 0; }

    unlink("/var/mobile/Media/ControlSixVoice/.control.sock");
    int server = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server < 0) { close(lock); [pool drain]; return 71; }
    struct sockaddr_un address;
    memset(&address, 0, sizeof(address));
    address.sun_family = AF_UNIX;
    address.sun_len = sizeof(address);
    strcpy(address.sun_path, "/var/mobile/Media/ControlSixVoice/.control.sock");
    if (bind(server, (struct sockaddr *)&address, sizeof(address)) != 0 ||
        chmod(address.sun_path, 0600) != 0 || listen(server, 2) != 0) {
        close(server); unlink(address.sun_path); close(lock); [pool drain]; return 71;
    }

    AVAudioSession *session = [AVAudioSession sharedInstance];
    NSError *error = nil;
    if (![session setCategory:AVAudioSessionCategoryPlayAndRecord error:&error] ||
        ![session setActive:YES error:&error]) {
        close(server); unlink(address.sun_path); close(lock); [pool drain]; return 69;
    }

    NSDate *date = [NSDate date];
    long long milliseconds = (long long)([date timeIntervalSince1970] * 1000.0);
    NSString *name = [NSString stringWithFormat:@"ControlSix-Voice-%lld-%d.m4a", milliseconds, getpid()];
    NSString *path = [@"/var/mobile/Media/Recordings" stringByAppendingPathComponent:name];
    NSURL *url = [NSURL fileURLWithPath:path];
    NSDictionary *settings = [NSDictionary dictionaryWithObjectsAndKeys:
        [NSNumber numberWithUnsignedInt:1633772320], AVFormatIDKey,
        [NSNumber numberWithDouble:44100.0], AVSampleRateKey,
        [NSNumber numberWithInt:1], AVNumberOfChannelsKey,
        [NSNumber numberWithInt:32000], AVEncoderBitRateKey, nil];
    AVAudioRecorder *recorder = [[AVAudioRecorder alloc] initWithURL:url settings:settings error:&error];
    if (!recorder || ![recorder record]) {
        [recorder release];
        [session setActive:NO error:NULL];
        close(server); unlink(address.sun_path); close(lock); [pool drain]; return 69;
    }

    struct sigaction action;
    memset(&action, 0, sizeof(action));
    action.__sigaction_u.__sa_handler = terminateHandler;
    sigaction(SIGTERM, &action, NULL);

    while (!shouldStop && [recorder isRecording]) {
        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(server, &readSet);
        struct timeval timeout = {1, 0};
        int ready = select(server + 1, &readSet, NULL, NULL, &timeout);
        if (ready < 0) { if (errno == EINTR) continue; break; }
        if (ready == 0) continue;
        int client = accept(server, NULL, NULL);
        if (client < 0) continue;
        char command = 0;
        if (recv(client, &command, 1, 0) == 1) {
            char reply = (command == 'S') ? '0' : '1';
            send(client, &reply, 1, 0);
            if (command == 'S') shouldStop = 1;
        }
        close(client);
    }

    [recorder stop];
    [recorder release];
    [session setActive:NO error:NULL];
    close(server);
    unlink(address.sun_path);
    close(lock);
    writeIndex(readIndex() + 1);
    [pool drain];
    return 0;
}

static int importRecordings(void) {
    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    NSArray *files = [[NSFileManager defaultManager] contentsOfDirectoryAtPath:@"/var/mobile/Media/Recordings" error:NULL];
    unsigned long long count = 0;
    for (NSString *file in files) {
        if ([file hasPrefix:@"ControlSix-Voice-"] && [[file pathExtension] isEqualToString:@"m4a"]) count++;
    }
    writeIndex(count);
    [pool drain];
    return count > 0 ? 0 : 1;
}

int main(int argc, char **argv) {
    if (argc != 2) return 64;
    if (strcmp(argv[1], "start") == 0) return record();
    if (strcmp(argv[1], "import") == 0) return importRecordings();
    return 64;
}
