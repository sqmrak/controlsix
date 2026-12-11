static uintptr_t sub_1EB00();
static int dword_2BE98 = -1;
static int dword_2BE9C = -1;
static uintptr_t sub_15190() {
    Class cls = objc_getClass("SBMediaController");
    if (cls && [cls respondsToSelector:@selector(sharedInstance)]) return (uintptr_t)[cls performSelector:@selector(sharedInstance)];
    return 0;
}
static uintptr_t sub_EE5C() {
    Class cls = objc_getClass("SBAwayController");
    if (cls && [cls respondsToSelector:@selector(sharedAwayController)]) return (uintptr_t)[cls performSelector:@selector(sharedAwayController)];
    return 0;
}
static uintptr_t sub_EA54() {
    id controller = (id)sub_EE5C();
    if (controller && [controller respondsToSelector:@selector(isLocked)]) return (uintptr_t)[controller performSelector:@selector(isLocked)];
    return 0;
}
static uintptr_t sub_179C6() {
    id controller = (id)sub_EE5C();
    if (controller && [controller respondsToSelector:@selector(unlockWithSound:)]) return (uintptr_t)[controller performSelector:@selector(unlockWithSound:) withObject:(id)1];
    return 0;
}
static uintptr_t sub_12128() {
    id controller = (id)sub_EE5C();
    if (controller && [controller respondsToSelector:@selector(cameraIsVisible)] && [controller performSelector:@selector(cameraIsVisible)]) return 1;
    if (controller && [controller respondsToSelector:@selector(cameraIsActive)]) return (uintptr_t)[controller performSelector:@selector(cameraIsActive)];
    return 0;
}
static uintptr_t sub_CF98() {
    id application = (id)sub_1EB00();
    if (application && [application respondsToSelector:@selector(displayIdentifier)]) return (uintptr_t)[application performSelector:@selector(displayIdentifier)];
    if (application && [application respondsToSelector:@selector(bundleIdentifier)]) return (uintptr_t)[application performSelector:@selector(bundleIdentifier)];
    return 0;
}
static uintptr_t sub_1EB00() {
    id controller = (id)sub_15190();
    if (controller && [controller respondsToSelector:@selector(nowPlayingApplication)]) return (uintptr_t)[controller performSelector:@selector(nowPlayingApplication)];
    return 0;
}
static uintptr_t sub_10E78() {
    id controller = (id)sub_15190();
    if (controller && [controller respondsToSelector:@selector(isPlaying)]) return (uintptr_t)[controller performSelector:@selector(isPlaying)];
    return 0;
}
static uintptr_t sub_10ECA() {
    sub_1F0FC();
    id bundle = (id)sub_CF98();
    if ([bundle isEqualToString:@"com.google.ios.youtube"]) return (uintptr_t)sub_1F1B0(dword_2BE98, (int)bundle);
    if ([bundle isEqualToString:@"com.tele.tele6ram"]) return (uintptr_t)sub_1F1B0(dword_2BE9C, (int)bundle);
    if ([bundle length]) return 0;
    id result = (id)sub_1F1B0(dword_2BE98, (int)@"com.google.ios.youtube");
    id playing = [result objectForKey:@"playing"];
    if (![playing boolValue]) {
        result = (id)sub_1F1B0(dword_2BE9C, (int)@"com.tele.tele6ram");
        playing = [result objectForKey:@"playing"];
        if (![playing boolValue]) return 0;
    }
    return (uintptr_t)result;
}
static uintptr_t sub_69CC() {
    NSCalendar *calendar = [NSCalendar currentCalendar];
    NSDateComponents *components = [calendar components:NSHourCalendarUnit fromDate:[NSDate date]];
    return [components hour] < 6;
}
static uintptr_t sub_C80C() {
    NSFileManager *manager = [NSFileManager defaultManager];
    if ([manager fileExistsAtPath:@"/usr/libexec/telegacynotifd"] && [manager fileExistsAtPath:@"/Library/MobileSubstrate/DynamicLibraries/TelegacyNotifBridge.dylib"]) return (uintptr_t)@"com.tele.telegacynotif";
    if ([manager fileExistsAtPath:@"/usr/libexec/tele6ram-notifierd"] && [manager fileExistsAtPath:@"/Library/MobileSubstrate/DynamicLibraries/Tele6ramNotifierBridge.dylib"]) return (uintptr_t)@"com.tele.tele6ram.notifier";
    return 0;
}
static uintptr_t sub_1ED10() {
    Class cls = objc_getClass("AVSystemController");
    if (cls && [cls respondsToSelector:@selector(sharedAVSystemController)]) return (uintptr_t)[cls performSelector:@selector(sharedAVSystemController)];
    return 0;
}
static uintptr_t sub_1F0FC() {
    if (dword_2BE98 <= -1) notify_register_check("com.controlsix.ios6/media/status/youtube", &dword_2BE98);
    if (dword_2BE9C <= -1) notify_register_check("com.controlsix.ios6/media/status/telegacy", &dword_2BE9C);
    if (dword_2BEA0 <= -1) notify_register_check("com.controlsix.ios6/media/seek/youtube", &dword_2BEA0);
    if (dword_2BEA4 <= -1) return notify_register_check("com.controlsix.ios6/media/seek/telegacy", &dword_2BEA4);
    return dword_2BEA4;
}
static uintptr_t sub_1EB48() {
    if ([dword_2BF28 count]) return dword_2BF28;
    id controller = (id)sub_15190();
    if (!controller) return 0;
    id value = [controller respondsToSelector:@selector(nowPlayingInfo)]
        ? [controller performSelector:@selector(nowPlayingInfo)] : nil;
    if ([value isKindOfClass:[NSDictionary class]]) return (uintptr_t)value;
    value = [controller respondsToSelector:@selector(_nowPlayingInfo)]
        ? [controller performSelector:@selector(_nowPlayingInfo)] : nil;
    if ([value isKindOfClass:[NSDictionary class]]) return (uintptr_t)value;
    return 0;
}
static uintptr_t sub_146EE() {
    id bundle = (id)sub_CF98();
    if (![bundle length]) {
        id info = (id)sub_10ECA();
        id candidate = [info objectForKey:@"bundle"];
        if ([candidate isKindOfClass:[NSString class]]) return (uintptr_t)candidate;
    }
    return (uintptr_t)bundle;
}
static uintptr_t sub_1363C() {
    id controller = (id)sub_15190();
    if (!controller) return (uintptr_t)-1;
    if ([controller respondsToSelector:@selector(shuffleMode)]) return (uintptr_t)[controller performSelector:@selector(shuffleMode)];
    if ([controller respondsToSelector:@selector(currentShuffleMode)]) return (uintptr_t)[controller performSelector:@selector(currentShuffleMode)];
    if ([controller respondsToSelector:@selector(isShuffleEnabled)]) return (uintptr_t)[controller performSelector:@selector(isShuffleEnabled)];
    return (uintptr_t)-1;
}
static uintptr_t sub_E264() {
    Class cls = objc_getClass("SBBulletinListController");
    if (cls && [cls respondsToSelector:@selector(sharedInstanceIfExists)]) {
        id list = [cls performSelector:@selector(sharedInstanceIfExists)];
        if (list) {
            const char *names[] = {"isActive", "listViewIsActive", "isAnimating", "isShowingTabView", "weeAppIsFullScreen"};
            BOOL any = NO;
            for (int i = 0; i < 5; i++) {
                SEL selector = sel_registerName(names[i]);
                if ([list respondsToSelector:selector]) {
                    if ([list performSelector:selector]) return 1;
                    any = YES;
                }
            }
            if (any) return 0;
        }
    }
    for (UIWindow *window in [[UIApplication sharedApplication] windows]) {
        if (![window isHidden] && [window alpha] >= 0.01f) {
            NSString *name = NSStringFromClass([window class]);
            if (!name) return 1;
            if ([name rangeOfString:@"Bulletin"].location != NSNotFound) return 1;
        }
    }
    return 0;
}
static uintptr_t sub_2171C() { sub_1FC98(0); return 0; }
static uintptr_t sub_21730() { sub_1FCE8(0); return 0; }
static uintptr_t sub_21744() { sub_1FCE8(0); return 0; }
static uintptr_t sub_CA48() {
    UIImage *icon = nil;
    id application = (id)sub_1EB00();
    id path = (id)sub_1D154((uintptr_t)application);
    if (path) icon = (UIImage *)sub_1E73E((uintptr_t)path);
    if (!icon) {
        NSArray *paths = [NSArray arrayWithObjects:@"/Applications/Music~iphone.app", @"/Applications/MobileMusicPlayer.app", nil];
        for (NSString *candidate in paths) {
            icon = (UIImage *)sub_1E73E((uintptr_t)candidate);
            if (icon) break;
        }
    }
    if (!icon) return 0;
    UIGraphicsBeginImageContextWithOptions(CGSizeMake(29.0, 29.0), NO, 0.0);
    [icon drawInRect:CGRectMake(0, 0, 29.0, 29.0)];
    UIImage *result = UIGraphicsGetImageFromCurrentImageContext();
    UIGraphicsEndImageContext();
    return (uintptr_t)result;
}
static uintptr_t sub_CB94() {
    id controller = (id)sub_15190();
    if (controller) {
        NSArray *selectors = [NSArray arrayWithObjects:@"nowPlayingTitle", @"trackTitle", @"title", nil];
        for (NSString *name in selectors) {
            SEL selector = NSSelectorFromString(name);
            if ([controller respondsToSelector:selector]) {
                id value = [controller performSelector:selector];
                if ([value isKindOfClass:[NSString class]] && [value length]) return (uintptr_t)value;
            }
        }
    }
    id info = (id)sub_1EB48();
    if ([info isKindOfClass:[NSDictionary class]]) {
        NSArray *keys = [NSArray arrayWithObjects:@"kMRMediaRemoteNowPlayingInfoTitle", @"MPMediaItemPropertyTitle", @"Title", @"title", nil];
        for (NSString *key in keys) {
            id value = [info objectForKey:key];
            if ([value isKindOfClass:[NSString class]] && [value length]) return (uintptr_t)value;
        }
    }
    return (uintptr_t)@"Unknown";
}
