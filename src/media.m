#import "CSCompat.h"
#import <CydiaSubstrate.h>
#import <notify.h>

static id youtubeController;
static id mlPlayer;
static id telegramPlayer;
static id telegramStatus;
static BOOL youtubePlaying;
static BOOL telegramPlaying;
static BOOL youtubeHasDuration;
static int youtubeStatusToken = -1;
static int telegramStatusToken = -1;
static int youtubeSeekToken = -1;
static int telegramSeekToken = -1;

static id (*origYTInit)(id, SEL);
static id (*origYTInit1)(id, SEL, id, id, id, id, id);
static id (*origYTInit2)(id, SEL, id, id, id, id, id, double, id, BOOL, BOOL);
static void (*origYTPlay)(id, SEL);
static void (*origYTPause)(id, SEL);
static void (*origYTProgress)(id, SEL);
static void (*origYTFinish)(id, SEL);
static void (*origYTStatePlaying)(id, SEL);
static void (*origYTStatePaused)(id, SEL);
static void (*origYTStateFinished)(id, SEL);
static void (*origYTTime)(id, SEL, double);
static void (*origYTDealloc)(id, SEL);

static id (*origMLInit)(id, SEL);
static void (*origMLPlay)(id, SEL);
static void (*origMLPause)(id, SEL);
static void (*origMLDealloc)(id, SEL);

static id (*origTGInit)(id, SEL);
static void (*origTGSetStatus)(id, SEL, id);
static void (*origTGDealloc)(id, SEL);

static id csIvarValue(id object, const char *name) {
    if (!object) return nil;
    Ivar ivar = class_getInstanceVariable([object class], name);
    return ivar ? object_getIvar(object, ivar) : nil;
}

static id csValue(id object, const char *first, const char *second) {
    if (!object) return nil;
    SEL selector = sel_registerName(first);
    if ([object respondsToSelector:selector]) return [object performSelector:selector];
    if (second) {
        selector = sel_registerName(second);
        if ([object respondsToSelector:selector]) return [object performSelector:selector];
    }
    return nil;
}

static double csDouble(id object, const char *first, const char *second) {
    id value = csValue(object, first, second);
    return value ? [value doubleValue] : 0.0;
}

static id csPlayer(id object) {
    id player = csIvarValue(object, "_player");
    if (!player) player = csIvarValue(object, "player_");
    if (object && !player) player = [object valueForKey:@"player"];
    return player;
}

static void csSetTelegramStatus(id status) {
    @synchronized([NSObject class]) {
        if (telegramStatus != status) {
            [telegramStatus release];
            telegramStatus = [status retain];
        }
    }
}

static id csTelegramStatus(void) {
    @synchronized([NSObject class]) {
        return [[telegramStatus retain] autorelease];
    }
}

static id youtubePlayer(void) {
    id player = csPlayer(youtubeController);
    return player ? player : mlPlayer;
}

static void postPlaybackChanged(void) {
    notify_post("com.controlsix.ios6/media/playback-changed");
}

static void publishStatus(const char *name, int *token, double duration, double elapsed, BOOL playing) {
    uint64_t state = 0;
    if (duration > 1.0) {
        double position = elapsed;
        if (position < 0.0) position = 0.0;
        if (position > duration) position = duration;
        uint64_t elapsedValue = (uint64_t)llround(position * 100.0);
        uint32_t elapsedTicks = (uint32_t)elapsedValue;
        if (elapsedTicks >= 0x7FFFFFFF || (elapsedValue >> 32) != 0) elapsedTicks = 0x7FFFFFFF;
        uint64_t durationValue = (uint64_t)llround(duration * 100.0);
        uint32_t durationTicks = (uint32_t)durationValue;
        BOOL durationValid = (durationValue >> 32) == 0;
        if (durationTicks >= 0x7FFFFFFF) durationTicks = 0x7FFFFFFF;
        if (!durationValid) durationTicks = 0x7FFFFFFF;
        uint32_t high = 0xC0000000u;
        uint32_t low = durationTicks;
        high |= low >> 1;
        if (!playing) high = 0x80000000u | (low >> 1);
        low = (low << 31) + 1;
        state = ((uint64_t)high << 32 | low) + elapsedTicks - 1;
    }
    if (*token < 0) notify_register_check(name, token);
    if (*token >= 0) notify_set_state(*token, state);
    notify_post(name);
    postPlaybackChanged();
}

static void publishYouTube(void) {
    id player = youtubePlayer();
    if (player) {
        double duration = csDouble(player, "totalMediaTime", "totalTime");
        double elapsed = csDouble(player, "currentMediaTime", "mediaTime");
        id playingValue = csValue(player, "isPlaying", NULL);
        BOOL playing = playingValue ? [playingValue boolValue] : NO;
        youtubePlaying = playing;
        youtubeHasDuration = duration > 1.0;
        publishStatus("com.controlsix.ios6/media/status/youtube", &youtubeStatusToken, duration, elapsed, playing || youtubePlaying);
    } else {
        publishStatus("com.controlsix.ios6/media/status/youtube", &youtubeStatusToken, 0, 0, NO);
    }
}

static void publishTelegram(void) {
    id player = telegramPlayer;
    double duration = 0;
    double elapsed = 0;
    BOOL playing = NO;
    if (player) {
        duration = csDouble(player, "duration", NULL);
        elapsed = csDouble(player, "offset", NULL);
        id paused = csValue(player, "paused", NULL);
        playing = paused ? ![paused boolValue] : YES;
        id rate = csValue(player, "rate", NULL);
        double rateValue = rate ? [rate doubleValue] : 1.0;
        if (rateValue > 0.0 && playing) {
            double timestamp = csDouble(player, "timestamp", NULL);
            if (timestamp > 0.0) elapsed = timestamp;
        }
    }
    telegramPlaying = playing;
    publishStatus("com.controlsix.ios6/media/status/telegacy", &telegramStatusToken, duration, elapsed, playing);
}

static id youtubeInit(id self, SEL _cmd) {
    id result = origYTInit ? origYTInit(self, _cmd) : self;
    youtubeController = result;
    publishYouTube();
    return result;
}

static id youtubeInit1(id self, SEL _cmd, id a, id b, id c, id d, id e) {
    id result = origYTInit1 ? origYTInit1(self, _cmd, a, b, c, d, e) : self;
    youtubeController = result;
    youtubePlaying = NO;
    youtubeHasDuration = NO;
    publishYouTube();
    return result;
}

static id youtubeInit2(id self, SEL _cmd, id a, id b, id c, id d, id e, double f, id g, BOOL h, BOOL i) {
    id result = origYTInit2 ? origYTInit2(self, _cmd, a, b, c, d, e, f, g, h, i) : self;
    youtubeController = result;
    youtubePlaying = i;
    youtubeHasDuration = NO;
    publishYouTube();
    return result;
}

static void youtubePlay(id self, SEL _cmd) {
    if (origYTPlay) origYTPlay(self, _cmd);
    youtubePlaying = YES;
    youtubeController = self;
    publishYouTube();
}

static void youtubePause(id self, SEL _cmd) {
    if (origYTPause) origYTPause(self, _cmd);
    youtubePlaying = NO;
    youtubeController = self;
    publishYouTube();
}

static void youtubeProgress(id self, SEL _cmd) {
    if (origYTProgress) origYTProgress(self, _cmd);
    youtubeController = self;
    if (!youtubeHasDuration) publishYouTube();
}

static void youtubeFinish(id self, SEL _cmd) {
    if (origYTFinish) origYTFinish(self, _cmd);
    youtubePlaying = NO;
    youtubeController = self;
    publishYouTube();
}

static void youtubeStatePlaying(id self, SEL _cmd) {
    if (origYTStatePlaying) origYTStatePlaying(self, _cmd);
    youtubePlaying = YES;
    youtubeController = self;
    publishYouTube();
}

static void youtubeStatePaused(id self, SEL _cmd) {
    if (origYTStatePaused) origYTStatePaused(self, _cmd);
    youtubePlaying = NO;
    youtubeController = self;
    publishYouTube();
}

static void youtubeStateFinished(id self, SEL _cmd) {
    if (origYTStateFinished) origYTStateFinished(self, _cmd);
    youtubePlaying = NO;
    youtubeController = self;
    publishYouTube();
}

static void youtubeTime(id self, SEL _cmd, double time) {
    if (origYTTime) origYTTime(self, _cmd, time);
    youtubeController = self;
    if (!youtubeHasDuration) publishYouTube();
}

static void youtubeDealloc(id self, SEL _cmd) {
    if (youtubeController == self) {
        youtubeController = nil;
        youtubePlaying = NO;
        youtubeHasDuration = NO;
        publishYouTube();
    }
    if (origYTDealloc) origYTDealloc(self, _cmd);
}

static id mlInit(id self, SEL _cmd) {
    id result = origMLInit ? origMLInit(self, _cmd) : self;
    if (!youtubeController) {
        mlPlayer = result;
        youtubePlaying = NO;
        youtubeHasDuration = NO;
        publishYouTube();
    }
    return result;
}

static void mlPlay(id self, SEL _cmd) {
    if (youtubeController && mlPlayer != self) {
        if (origMLPlay) origMLPlay(self, _cmd);
        return;
    }
    mlPlayer = self;
    youtubePlaying = YES;
    if (origMLPlay) origMLPlay(self, _cmd);
    publishYouTube();
}

static void mlPause(id self, SEL _cmd) {
    if (youtubeController && mlPlayer != self) {
        if (origMLPause) origMLPause(self, _cmd);
        return;
    }
    mlPlayer = self;
    youtubePlaying = NO;
    if (origMLPause) origMLPause(self, _cmd);
    publishYouTube();
}

static void mlDealloc(id self, SEL _cmd) {
    if (mlPlayer == self) {
        mlPlayer = nil;
        youtubePlaying = NO;
    }
    if (origMLDealloc) origMLDealloc(self, _cmd);
}

static id telegramInit(id self, SEL _cmd) {
    id result = origTGInit ? origTGInit(self, _cmd) : self;
    telegramPlayer = result;
    publishTelegram();
    return result;
}

static void telegramSetStatus(id self, SEL _cmd, id status) {
    if (origTGSetStatus) origTGSetStatus(self, _cmd, status);
    telegramPlayer = self;
    csSetTelegramStatus(status);
    publishTelegram();
}

static void telegramDealloc(id self, SEL _cmd) {
    if (telegramPlayer == self) {
        telegramPlayer = nil;
        csSetTelegramStatus(nil);
        publishStatus("com.controlsix.ios6/media/status/telegacy", &telegramStatusToken, 0, 0, NO);
    }
    if (origTGDealloc) origTGDealloc(self, _cmd);
}

static void requestStatusToken(int token) {
    NSBundle *bundle = [NSBundle mainBundle];
    NSString *identifier = [bundle bundleIdentifier];
    if ([identifier isEqualToString:@"com.google.ios.youtube"]) publishYouTube();
    else if ([identifier isEqualToString:@"com.tele.tele6ram"]) publishTelegram();
}

static void seekRequestedToken(int token, const char *name) {
    uint64_t state = 0;
    if (token < 0) return;
    if (notify_get_state(token, &state) != 0) return;
    double position = (double)(state & 0x7FFFFFFF) / 100.0;
    NSBundle *bundle = [NSBundle mainBundle];
    NSString *identifier = [bundle bundleIdentifier];
    if ([identifier isEqualToString:@"com.google.ios.youtube"]) {
        id player = youtubePlayer();
        double total = csDouble(player, "totalMediaTime", "totalTime");
        if (total > 1.0) {
            if (position < 0.0) position = 0.0;
            if (position > total - 0.05) position = total - 0.05;
            if (position < 0.0) position = 0.0;
            if ([youtubeController respondsToSelector:@selector(didStartScrubbing)] &&
                [youtubeController respondsToSelector:@selector(didSeekToTime:)] &&
                [youtubeController respondsToSelector:@selector(didEndScrubbing)]) {
                [youtubeController performSelector:@selector(didStartScrubbing)];
                [youtubeController performSelector:@selector(didSeekToTime:) withObject:[NSNumber numberWithDouble:position]];
                [youtubeController performSelector:@selector(didEndScrubbing)];
            } else if ([player respondsToSelector:@selector(seekToTime:)]) {
                [player performSelector:@selector(seekToTime:) withObject:[NSNumber numberWithDouble:position]];
            }
            publishYouTube();
        }
    } else if ([identifier isEqualToString:@"com.tele.tele6ram"]) {
        double duration = csDouble(telegramPlayer, "duration", NULL);
        if (duration > 1.0 && [telegramPlayer respondsToSelector:@selector(controlSeekToPosition:)]) {
            double fraction = position / duration;
            if (fraction > 1.0) fraction = 1.0;
            if (fraction < 0.0) fraction = 0.0;
            [telegramPlayer performSelector:@selector(controlSeekToPosition:) withObject:[NSNumber numberWithDouble:fraction]];
        }
    }
}

void CSInstallMediaHooks(NSString *identifier) {
    static int requestToken = -1;
    notify_register_dispatch("com.controlsix.ios6/media/request-status", &requestToken, dispatch_get_main_queue(), ^(int token) {
        requestStatusToken(token);
    });
    if ([identifier isEqualToString:@"com.google.ios.youtube"]) {
        notify_register_dispatch("com.controlsix.ios6/media/seek/youtube", &youtubeSeekToken, dispatch_get_main_queue(), ^(int token) {
            seekRequestedToken(token, "com.controlsix.ios6/media/seek/youtube");
        });
        Class controller = objc_getClass("YTPlayerController");
        MSHookMessageEx(controller, @selector(init), (IMP)youtubeInit, (IMP *)&origYTInit);
        MSHookMessageEx(controller, @selector(initWithServices:navigation:playerView:player:video:source:), (IMP)youtubeInit1, (IMP *)&origYTInit1);
        MSHookMessageEx(controller, @selector(initWithPlayerServices:playerView:player:video:source:initialMediaTime:subtitlesConfig:startPlayback:), (IMP)youtubeInit2, (IMP *)&origYTInit2);
        MSHookMessageEx(controller, @selector(playbackDidPlay), (IMP)youtubePlay, (IMP *)&origYTPlay);
        MSHookMessageEx(controller, @selector(playbackDidPause), (IMP)youtubePause, (IMP *)&origYTPause);
        MSHookMessageEx(controller, @selector(playbackDidProgress), (IMP)youtubeProgress, (IMP *)&origYTProgress);
        MSHookMessageEx(controller, @selector(playbackDidFinish), (IMP)youtubeFinish, (IMP *)&origYTFinish);
        MSHookMessageEx(controller, @selector(playerStateDidChangeToPlaying), (IMP)youtubeStatePlaying, (IMP *)&origYTStatePlaying);
        MSHookMessageEx(controller, @selector(playerStateDidChangeToPaused), (IMP)youtubeStatePaused, (IMP *)&origYTStatePaused);
        MSHookMessageEx(controller, @selector(playerStateDidChangeToFinished), (IMP)youtubeStateFinished, (IMP *)&origYTStateFinished);
        MSHookMessageEx(controller, @selector(currentMediaTimeDidChangeToTime:), (IMP)youtubeTime, (IMP *)&origYTTime);
        MSHookMessageEx(controller, @selector(dealloc), (IMP)youtubeDealloc, (IMP *)&origYTDealloc);
        Class player = objc_getClass("MLPlayer");
        MSHookMessageEx(player, @selector(init), (IMP)mlInit, (IMP *)&origMLInit);
        MSHookMessageEx(player, @selector(play), (IMP)mlPlay, (IMP *)&origMLPlay);
        MSHookMessageEx(player, @selector(pause), (IMP)mlPause, (IMP *)&origMLPause);
        MSHookMessageEx(player, @selector(dealloc), (IMP)mlDealloc, (IMP *)&origMLDealloc);
    } else if ([identifier isEqualToString:@"com.tele.tele6ram"]) {
        notify_register_dispatch("com.controlsix.ios6/media/seek/telegacy", &telegramSeekToken, dispatch_get_main_queue(), ^(int token) {
            seekRequestedToken(token, "com.controlsix.ios6/media/seek/telegacy");
        });
        Class player = objc_getClass("TGMusicPlayer");
        MSHookMessageEx(player, @selector(init), (IMP)telegramInit, (IMP *)&origTGInit);
        MSHookMessageEx(player, @selector(setCurrentStatus:), (IMP)telegramSetStatus, (IMP *)&origTGSetStatus);
        MSHookMessageEx(player, @selector(dealloc), (IMP)telegramDealloc, (IMP *)&origTGDealloc);
    }
}
