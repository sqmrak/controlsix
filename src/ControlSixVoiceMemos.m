#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <CoreFoundation/CoreFoundation.h>
#import <CydiaSubstrate.h>
#import <dispatch/dispatch.h>
#import <fcntl.h>
#import <unistd.h>
#import <stdlib.h>

static unsigned long long lastIndexed;
static void (*originalApplicationDidBecomeActive)(id, SEL, id);

static unsigned long long readLastIndexed(void) {
    int fd = open("/var/mobile/Media/ControlSixVoice/.last-indexed", O_RDONLY);
    if (fd < 0) return 0;
    char buffer[32];
    memset(buffer, 0, sizeof(buffer));
    ssize_t count = read(fd, buffer, 31);
    close(fd);
    if (count < 1) return 0;
    return strtoull(buffer, NULL, 10);
}

static void reloadTable(id view) {
    if ([view isKindOfClass:[UITableView class]]) {
        Class controller = objc_getClass("RCSavedRecordingsViewController");
        if (controller) {
            id source = [view dataSource];
            if ([source isKindOfClass:controller]) [view reloadData];
        }
    }
    for (UIView *subview in [view subviews]) reloadTable(subview);
}

static void refreshRecordings(void) {
    unsigned long long index = readLastIndexed();
    if (index == 0 || index == lastIndexed) return;
    Class model = objc_getClass("RCSavedRecordingsModel");
    if (!model) return;
    if (!class_getClassMethod(model, "invalidateSharedModel")) return;
    lastIndexed = index;
    [model invalidateSharedModel];
    for (UIWindow *window in [[UIApplication sharedApplication] windows]) reloadTable(window);
}

static void savedNotification(CFNotificationCenterRef center, void *observer, CFStringRef name, const void *object, CFDictionaryRef userInfo) {
    dispatch_async(dispatch_get_main_queue(), ^{
        refreshRecordings();
    });
}

static void hookedApplicationDidBecomeActive(id self, SEL _cmd, id application) {
    if (originalApplicationDidBecomeActive) originalApplicationDidBecomeActive(self, _cmd, application);
    refreshRecordings();
}

__attribute__((constructor)) static void ControlSixVoiceMemosInit(void) {
    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    lastIndexed = readLastIndexed();
    CFNotificationCenterAddObserver(CFNotificationCenterGetDarwinNotifyCenter(), NULL, savedNotification,
                                    CFSTR("com.controlsix.voice-memo-saved"), NULL,
                                    CFNotificationSuspensionBehaviorDeliverImmediately);
    Class delegate = objc_getClass("RecorderAppDelegate");
    MSHookMessageEx(delegate, @selector(applicationDidBecomeActive:), (IMP)hookedApplicationDidBecomeActive, (IMP *)&originalApplicationDidBecomeActive);
    [pool drain];
}
