#import "CSCompat.h"
#import <MediaPlayer/MediaPlayer.h>
#import <AVFoundation/AVFoundation.h>
#import <notify.h>
#import <dlfcn.h>
#import <sys/sysctl.h>

// the decompiler emits selector names as c strings, which the ios 6 runtime cannot dispatch
#define CSSelector(selector) _Generic((selector), \
    char *: sel_registerName, const char *: sel_registerName, default: CSExistingSelector)(selector)
static inline SEL CSExistingSelector(SEL selector) { return selector; }
#define objc_msgSend(receiver, selector, ...) \
    objc_msgSend((id)(receiver), CSSelector(selector), ##__VA_ARGS__)
#define objc_msgSend_stret(result, receiver, selector, ...) \
    objc_msgSend_stret(result, (id)(receiver), CSSelector(selector), ##__VA_ARGS__)

#include "parts/globals.inc"
#include "parts/descriptors.inc"
#include "parts/helpers.inc"
#include "parts/missing_stub.inc"
#include "parts/methods.inc"

void CSStartSpringBoard(void) {
    sub_1FC98(nil);
    sub_1FCE8(nil);
}
