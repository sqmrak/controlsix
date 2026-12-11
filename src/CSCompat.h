#import "CSClasses.h"
#import <spawn.h>
#import <poll.h>
#import <objc/runtime.h>
#import <sys/socket.h>
#import <sys/time.h>
#import <netinet/in.h>
#import <arpa/inet.h>
#import <Block.h>
#define BYTE4(x) (*((uint8_t *)&(x) + 4))
#define WORD1(x) (*((uint16_t *)&(x) + 1))
#define __CFSUB__(a,b,c) ((a) - (b))
#define BYTE1(x) (*((uint8_t *)&(x) + 1))
#define LOBYTE(x) (*(uint8_t *)&(x))
#define LOWORD(x) (*(uint16_t *)&(x))
#define HIBYTE(x) (*((uint8_t *)&(x) + 1))
#define HIWORD(x) (*((uint16_t *)&(x) + 1))

typedef uint32_t CSBits32;
typedef uint64_t CSBits64;

typedef struct { uint32_t reserved; uint32_t size; void *copy; void *dispose; const char *signature; } CSBlockDescriptor;
typedef struct { void *reserved; unsigned long size; void *copy; void *dispose; const char *signature; } Block_descriptor_1;
typedef struct { void *isa; int32_t flags; int32_t reserved; void *invoke; Block_descriptor_1 *descriptor; uint32_t lvar1; } Block_layout_5E2C;
typedef struct { void *isa; int32_t flags; int32_t reserved; void *invoke; Block_descriptor_1 *descriptor; uint32_t lvar1; } Block_layout_10A16;
typedef struct { void *isa; int32_t flags; int32_t reserved; void *invoke; Block_descriptor_1 *descriptor; uint32_t lvar1; } Block_layout_120C8;
typedef struct { void *isa; int32_t flags; int32_t reserved; void *invoke; Block_descriptor_1 *descriptor; uint32_t lvar1; uint32_t lvar2; uint32_t lvar3; uint32_t lvar4; } Block_layout_139E0;
typedef struct { void *isa; int32_t flags; int32_t reserved; void *invoke; Block_descriptor_1 *descriptor; uint32_t lvar1; } Block_layout_1B95A;
typedef union { int32_t i[2]; uint32_t u[2]; float f[2]; int32_t i32[2]; float f32[2]; } float32x2_t;
typedef union { int32_t i[4]; uint32_t u[4]; float f[4]; int32_t i32[4]; float f32[4]; } float32x4_t;
typedef union { int64_t i[2]; uint64_t u[2]; double f[2]; } float64x2_t;
static inline float32x4_t cs_vmin_f32(float32x4_t a, float32x4_t b) { float32x4_t r; for (int i=0;i<4;i++) r.f32[i]=a.f32[i]<b.f32[i]?a.f32[i]:b.f32[i]; return r; }
static inline float32x4_t cs_vmax_f32(float32x4_t a, float32x4_t b) { float32x4_t r; for (int i=0;i<4;i++) r.f32[i]=a.f32[i]>b.f32[i]?a.f32[i]:b.f32[i]; return r; }
extern char **environ;
static inline BOOL cs_responds(id obj, const char *selector) { return obj && [obj respondsToSelector:sel_registerName(selector)]; }
static inline BOOL cs_responds_sel(id obj, SEL selector) { return obj && [obj respondsToSelector:selector]; }
extern void *objc_autoreleasePoolPush(void);
extern void objc_autoreleasePoolPop(void *context);

#define cs_lodword(x) (*(uint32_t *)&(x))
#define cs_hidword(x) (*((uint32_t *)&(x) + 1))
#define cs_slodword(x) (*(int32_t *)&(x))
#define cs_shidword(x) (*((int32_t *)&(x) + 1))
static inline float cs_coerce_float(uint32_t x) { union { uint32_t i; float f; } u; u.i = x; return u.f; }
static inline double cs_coerce_double(uint64_t x) { union { uint64_t i; double d; } u; u.i = x; return u.d; }
static inline int cs_coerce_int(uint64_t x) { return (int)x; }
static inline unsigned int cs_coerce_uint(uint64_t x) { return (unsigned int)x; }

static inline int cs_memcmp(const void *a, const void *b, size_t n) { const unsigned char *x=a,*y=b; while(n--){ if(*x!=*y) return *x-*y; x++; y++; } return 0; }
