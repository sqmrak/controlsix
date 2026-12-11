#import "CSCompat.h"
#import <CydiaSubstrate.h>
#import <notify.h>
#import <dlfcn.h>

extern void CSStartSpringBoard(void);

static void CSInstallAppSide(void) {
    dispatch_after(dispatch_time(0, 600000000), dispatch_get_main_queue(), ^{
        [[CSAppSide shared] install];
    });
    dispatch_after(dispatch_time(0, 2600000000LL), dispatch_get_main_queue(), ^{
        [[CSAppSide shared] install];
    });
}

static void (*cs_orig_show_notifications)(id, SEL, id, CGPoint);
static void cs_hook_show_notifications(id self, SEL _cmd, id touch, CGPoint location) {
    [[CSController shared] dismissForSystemUI];
    if (cs_orig_show_notifications) cs_orig_show_notifications(self, _cmd, touch, location);
}

static void (*cs_orig_prepare_list)(id, SEL, BOOL, BOOL);
static void cs_hook_prepare_list(id self, SEL _cmd, BOOL animated, BOOL banner) {
    [[CSController shared] dismissForSystemUI];
    if (cs_orig_prepare_list) cs_orig_prepare_list(self, _cmd, animated, banner);
}

static void (*cs_orig_show_tab)(id, SEL, BOOL);
static void cs_hook_show_tab(id self, SEL _cmd, BOOL animated) {
    [[CSController shared] dismissForSystemUI];
    if (cs_orig_show_tab) cs_orig_show_tab(self, _cmd, animated);
}

static void (*cs_orig_activate_camera)(id, SEL);
static void cs_hook_activate_camera(id self, SEL _cmd) {
    [[CSController shared] dismissForSystemUI];
    if (cs_orig_activate_camera) cs_orig_activate_camera(self, _cmd);
}

static void (*cs_orig_camera_pan)(id, SEL, id);
static void cs_hook_camera_pan(id self, SEL _cmd, id recognizer) {
    UIGestureRecognizerState state = [(UIGestureRecognizer *)recognizer state];
    if (state == UIGestureRecognizerStateBegan || state == UIGestureRecognizerStateChanged)
        [[CSController shared] dismissForSystemUI];
    if (cs_orig_camera_pan) cs_orig_camera_pan(self, _cmd, recognizer);
}

static void (*cs_orig_camera_tap)(id, SEL, id);
static void cs_hook_camera_tap(id self, SEL _cmd, id recognizer) {
    UIGestureRecognizerState state = [(UIGestureRecognizer *)recognizer state];
    if (state == UIGestureRecognizerStateEnded)
        [[CSController shared] dismissForSystemUI];
    if (cs_orig_camera_tap) cs_orig_camera_tap(self, _cmd, recognizer);
}

static void (*cs_orig_menu_tap)(id, SEL);
static void cs_hook_menu_tap(id self, SEL _cmd) {
    [[CSController shared] dismissForSystemUI];
    if (cs_orig_menu_tap) cs_orig_menu_tap(self, _cmd);
}

static void (*cs_orig_menu_double_tap)(id, SEL);
static void cs_hook_menu_double_tap(id self, SEL _cmd) {
    [[CSController shared] dismissForSystemUI];
    if (cs_orig_menu_double_tap) cs_orig_menu_double_tap(self, _cmd);
}

static void (*cs_orig_become_key)(id, SEL);
static void cs_hook_become_key(id self, SEL _cmd) {
    if (cs_orig_become_key) cs_orig_become_key(self, _cmd);
    [[CSController shared] dismissForSystemUI];
}

static void (*cs_orig_springboard_double_tap)(id, SEL);
static void cs_hook_springboard_double_tap(id self, SEL _cmd) {
    [[CSController shared] dismissForSystemUI];
    if (cs_orig_springboard_double_tap) cs_orig_springboard_double_tap(self, _cmd);
}

static void (*cs_orig_menu_event)(id, SEL);
static void cs_hook_menu_event(id self, SEL _cmd) {
    [[CSController shared] dismissForSystemUI];
    if (cs_orig_menu_event) cs_orig_menu_event(self, _cmd);
}

static void (*cs_orig_application_launched)(id, SEL, id);
static void cs_hook_application_launched(id self, SEL _cmd, id application) {
    if (cs_orig_application_launched) cs_orig_application_launched(self, _cmd, application);
    CSStartSpringBoard();
}

static void CSHookExistingMethod(Class cls, SEL selector, IMP replacement, IMP *original) {
    if (cls && class_getInstanceMethod(cls, selector))
        MSHookMessageEx(cls, selector, replacement, original);
}

static void CSInstallSpringBoardHooks(void) {
    Class bulletin = objc_getClass("SBBulletinListController");
    CSHookExistingMethod(bulletin, @selector(handleShowNotificationsGestureBeganWithTouchLocation:), (IMP)cs_hook_show_notifications, (IMP *)&cs_orig_show_notifications);
    CSHookExistingMethod(bulletin, @selector(prepareToShowListViewAnimated:aboveBanner:), (IMP)cs_hook_prepare_list, (IMP *)&cs_orig_prepare_list);
    CSHookExistingMethod(bulletin, @selector(showTabViewAnimated:), (IMP)cs_hook_show_tab, (IMP *)&cs_orig_show_tab);
    Class away = objc_getClass("SBAwayController");
    CSHookExistingMethod(away, @selector(activateCamera), (IMP)cs_hook_activate_camera, (IMP *)&cs_orig_activate_camera);
    CSHookExistingMethod(away, @selector(handleCameraPanGesture:), (IMP)cs_hook_camera_pan, (IMP *)&cs_orig_camera_pan);
    CSHookExistingMethod(away, @selector(handleCameraTapGesture:), (IMP)cs_hook_camera_tap, (IMP *)&cs_orig_camera_tap);
    CSHookExistingMethod(away, @selector(handleMenuButtonTap), (IMP)cs_hook_menu_tap, (IMP *)&cs_orig_menu_tap);
    CSHookExistingMethod(away, @selector(handleMenuButtonDoubleTap), (IMP)cs_hook_menu_double_tap, (IMP *)&cs_orig_menu_double_tap);
    Class bulletinWindow = objc_getClass("SBBulletinWindowController");
    CSHookExistingMethod(bulletinWindow, @selector(_becomeKeyWindow), (IMP)cs_hook_become_key, (IMP *)&cs_orig_become_key);
    Class springboard = objc_getClass("SpringBoard");
    CSHookExistingMethod(springboard, @selector(_handleMenuButtonEvent), (IMP)cs_hook_menu_event, (IMP *)&cs_orig_menu_event);
    CSHookExistingMethod(springboard, @selector(handleMenuDoubleTap), (IMP)cs_hook_springboard_double_tap, (IMP *)&cs_orig_springboard_double_tap);
    CSHookExistingMethod(springboard, @selector(applicationDidFinishLaunching:), (IMP)cs_hook_application_launched, (IMP *)&cs_orig_application_launched);
}

__attribute__((constructor)) static void ControlSixInit(void) {
    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    NSBundle *bundle = [NSBundle mainBundle];
    NSString *identifier = [bundle bundleIdentifier];
    if ([identifier isEqualToString:@"com.apple.springboard"]) {
        CSInstallSpringBoardHooks();
    } else {
        if ([[[bundle bundlePath] pathExtension] isEqualToString:@"app"]) {
            CSInstallAppSide();
        }
        if ([identifier isEqualToString:@"com.google.ios.youtube"] ||
            [identifier isEqualToString:@"com.tele.tele6ram"]) {
            CSInstallMediaHooks(identifier);
        }
    }
    [pool drain];
}
