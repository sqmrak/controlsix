#import <Foundation/Foundation.h>
#import <CoreFoundation/CoreFoundation.h>
#import <notify.h>
#import <dlfcn.h>
#import <sys/sysctl.h>
#import <mach/mach.h>
#import <CydiaSubstrate.h>

static int torchLevel;
static int torchOn;
static int torchSupported;
static int torchRequested;
static int firmwarePatched;
static void *enableTorchAddress;
static void *disableTorchAddress;
static int (*originalEnableTorch)(void *, unsigned int, unsigned short);
static int (*originalDisableTorch)(void *, unsigned int);
static void (*forgetFirmware)(void *);
static void *enableTorchTarget;
static int enableTorchReceiver;

static void applyTorchLevel(void);
static int readTorchLevel(void);

static int readTorchLevel(void) {
    NSDictionary *preferences = [NSDictionary dictionaryWithContentsOfFile:@"/var/mobile/Library/Preferences/com.controlsix.torchboost.plist"];
    id value = [preferences objectForKey:@"Level"];
    int level = value ? [value intValue] : 3;
    if (level <= 1) level = 1;
    if (level >= 8) level = 8;
    torchLevel = level;
    return level;
}

static void applyTorchLevel(void) {
    if (!firmwarePatched || !torchOn || !enableTorchReceiver || !originalEnableTorch) return;
    int level = torchLevel > 1 ? torchLevel : 1;
    if (level >= 8) level = 8;
    originalEnableTorch((void *)enableTorchReceiver, (unsigned int)enableTorchTarget, (unsigned short)level);
}

static int hookEnableTorch(void *receiver, unsigned int target, unsigned short level) {
    enableTorchReceiver = (int)receiver;
    enableTorchTarget = (void *)target;
    int result = originalEnableTorch(receiver, target, level);
    if (target == 0) {
        torchOn = 0;
        notify_post("com.controlsix.torchboost/torchoff");
        return result;
    }
    if (result == 0) {
        torchOn = 1;
        if (firmwarePatched == 1) {
            if (forgetFirmware && enableTorchReceiver) forgetFirmware((void *)enableTorchReceiver);
            originalEnableTorch(receiver, target, level);
            firmwarePatched = 0;
        }
        applyTorchLevel();
        notify_post("com.controlsix.torchboost/torchon");
    }
    return result;
}

static int hookDisableTorch(void *receiver, unsigned int target) {
    torchOn = 0;
    notify_post("com.controlsix.torchboost/torchoff");
    return originalDisableTorch(receiver, target);
}

static void levelChanged(CFNotificationCenterRef center, void *observer, CFStringRef name, const void *object, CFDictionaryRef userInfo) {
    if (name) {
        char buffer[64];
        memset(buffer, 0, sizeof(buffer));
        CFStringGetCString(name, buffer, sizeof(buffer), kCFStringEncodingUTF8);
        size_t length = strlen(buffer);
        if (length) {
            int last = (unsigned char)buffer[length - 1];
            if ((unsigned int)(last - '1') <= 7) torchLevel = last - '0';
        }
    }
    applyTorchLevel();
}

static void reloadTorch(CFNotificationCenterRef center, void *observer, CFStringRef name, const void *object, CFDictionaryRef userInfo) {
    readTorchLevel();
    applyTorchLevel();
}

static int deviceSupported(void) {
    static int checked = 0;
    static int supported = 0;
    if (checked) return supported;
    char machine[64];
    memset(machine, 0, sizeof(machine));
    size_t size = 63;
    if (sysctlbyname("hw.machine", machine, &size, NULL, 0) == 0 &&
        strcmp(machine, "iPhone5,2") == 0) {
        NSDictionary *version = [NSDictionary dictionaryWithContentsOfFile:@"/System/Library/CoreServices/SystemVersion.plist"];
        if ([[version objectForKey:@"ProductBuildVersion"] isEqualToString:@"10B350"] &&
            [[version objectForKey:@"ProductVersion"] isEqualToString:@"6.1.4"]) {
            supported = 1;
        }
    }
    checked = 1;
    return supported;
}

__attribute__((constructor)) static void ControlSixTorchInit(void) {
    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
    if (deviceSupported()) {
        void *handle = dlopen("/System/Library/MediaCapture/H4ISP.mediacapture", RTLD_LAZY | RTLD_GLOBAL);
        if (handle) {
            enableTorchAddress = dlsym(handle, "_ZN5H4ISP18H4ISPCameraManager11EnableTorchEjt");
            forgetFirmware = dlsym(handle, "_ZN5H4ISP11H4ISPDevice18ISP_ForgetFirmwareEv");
            if (enableTorchAddress) {
                unsigned char *base = (unsigned char *)enableTorchAddress + 0x6562753;
                unsigned char table[] = {0x10, 0x20, 0x30, 0x40, 0x40, 0x40, 0x40, 0x40};
                unsigned char *cursor = base + 1;
                int ok = 1;
                for (int i = 1; i < 9; i++) {
                    unsigned char *entry = base + 8 * i;
                    if (entry[0] != 2 || entry[2] != 0) { ok = 0; break; }
                }
                if (ok) {
                    firmwarePatched = 1;
                    readTorchLevel();
                    MSHookFunction(enableTorchAddress, (void *)hookEnableTorch, (void **)&originalEnableTorch);
                    void *disable = dlsym(handle, "_ZN5H4ISP18H4ISPCameraManager12DisableTorchEj");
                    if (disable) MSHookFunction(disable, (void *)hookDisableTorch, (void **)&originalDisableTorch);
                    if (firmwarePatched) {
                        vm_address_t page = (vm_address_t)(base + 10) & ~(vm_page_size - 1);
                        vm_size_t bytes = round_page((vm_size_t)((vm_address_t)(base + 10) - page) + 64);
                        if (vm_protect(mach_task_self(), page, bytes, 0, VM_PROT_READ | VM_PROT_WRITE | VM_PROT_EXECUTE) == 0) {
                            for (int i = 0; i < 8; i++) cursor[8 * i] = table[i];
                            firmwarePatched = 1;
                        }
                    }
                }
                if (firmwarePatched) {
                    CFNotificationCenterRef center = CFNotificationCenterGetDarwinNotifyCenter();
                    for (int i = 1; i < 9; i++) {
                        CFStringRef name = (CFStringRef)[NSString stringWithFormat:@"%s%d", "com.controlsix.torchboost/level", i];
                        CFNotificationCenterAddObserver(center, NULL, levelChanged, name, NULL, CFNotificationSuspensionBehaviorDeliverImmediately);
                    }
                    CFNotificationCenterAddObserver(center, NULL, reloadTorch, CFSTR("com.controlsix.torchboost/reload"), NULL, CFNotificationSuspensionBehaviorCoalesce);
                }
            }
        }
    }
    [pool drain];
}
