// ONHMProgress: a progress bar for the client's first-launch asset check.
//
// While ONHMNativeGameView prepares its asset set (FUN_100bfb470, on a background queue) the
// screen only shows _status = "Preparing files…". Every file in ONHMAssetManifest.json is checked
// by FUN_100bfd5f4: lstat/size, then open(path, O_NOFOLLOW) and CC_SHA256_Update in 64 KB chunks.
// A file already in the set is hashed once; a missing one is hashed in the bundle, copied to
// <set>/<path>.partial-<uuid>, hashed there, renamed and hashed again (3 passes).
//
// The main executable's GOT entries for open and CC_SHA256_Update are rebound (fishhook, main
// image only). open() tells which manifest file is being worked on (files go in manifest order),
// the hashed bytes give the position inside it. Progress = bytes of the manifest behind that point
// out of the manifest total. A timer on the main queue draws a UIProgressView and a label under
// _status while _assetPreparing is set, and removes them when it clears, when the label says
// "Starting game…" or when the game view goes away.

#import <UIKit/UIKit.h>
#import <CommonCrypto/CommonDigest.h>
#import <mach-o/dyld.h>
#import <objc/runtime.h>
#import <os/lock.h>
#import <fcntl.h>
#import <stdarg.h>
#import "fishhook/fishhook.h"

static int (*orig_open)(const char *, int, ...);
static int (*orig_sha_update)(CC_SHA256_CTX *, const void *, CC_LONG);

static os_unfair_lock g_lock = OS_UNFAIR_LOCK_INIT;
static NSDictionary<NSString *, NSNumber *> *g_index;  // manifest path -> index
static uint64_t *g_size, *g_before;                    // per file: bytes, bytes of earlier files
static NSUInteger g_count;
static uint64_t g_total;
static NSString *g_setDir;    // "/ONHMAssetSets/<manifest sha>/": the set being filled
static long g_cur = -1;       // file being checked
static uint64_t g_curHashed;  // bytes hashed for it so far
static int g_curOpens, g_curPasses;
static uint64_t g_done;       // monotonic progress in manifest bytes
static volatile bool g_stopped;

// <...>/ONHMAssets/<path> or <...>/ONHMAssetSets/<sha>/<path>[.partial-<uuid>] -> <path>.
static NSString *manifestPath(NSString *p, BOOL *inSet) {
    NSRange r = [p rangeOfString:@"/ONHMAssetSets/"];
    if (r.location != NSNotFound) {
        NSString *rest = [p substringFromIndex:NSMaxRange(r)];
        NSRange slash = [rest rangeOfString:@"/"];
        if (slash.location == NSNotFound) return nil;
        *inSet = [p rangeOfString:g_setDir].location != NSNotFound;
        p = [rest substringFromIndex:slash.location + 1];
    } else {
        r = [p rangeOfString:@"/ONHMAssets/"];
        if (r.location == NSNotFound) return nil;
        *inSet = NO;
        p = [p substringFromIndex:NSMaxRange(r)];
    }
    NSRange partial = [p rangeOfString:@".partial-" options:NSBackwardsSearch];
    if (partial.location != NSNotFound && [p rangeOfString:@"/" options:0
            range:NSMakeRange(partial.location, p.length - partial.location)].location == NSNotFound)
        p = [p substringToIndex:partial.location];
    return p;
}

static void advance(void) {  // g_lock held
    if (g_cur < 0) return;
    uint64_t size = g_size[g_cur], want = size * (uint64_t)g_curPasses;
    uint64_t in = want ? (g_curHashed >= want ? size : (uint64_t)((double)g_curHashed / want * size)) : size;
    uint64_t done = g_before[g_cur] + in;
    if (done > g_done) g_done = done;
}

static void noteOpen(const char *cpath) {
    @autoreleasepool {
        NSString *path = [NSString stringWithUTF8String:cpath];
        if (!path) return;
        BOOL inSet = NO;
        NSString *rel = manifestPath(path, &inSet);
        NSNumber *idx = rel ? g_index[rel] : nil;
        if (!idx) return;
        long k = idx.longValue;
        os_unfair_lock_lock(&g_lock);
        if (k > g_cur) {
            advance();
            g_cur = k;
            g_curHashed = 0;
            g_curOpens = 1;
            // A first look inside the set is the "already there?" check: one pass if it is.
            g_curPasses = inSet ? 1 : 3;
            advance();
        } else if (k == g_cur) {
            g_curOpens++;
            if (g_curOpens > g_curPasses) g_curPasses = g_curOpens + 2;  // set copy was bad: source, partial, final
        }
        os_unfair_lock_unlock(&g_lock);
    }
}

static int hook_open(const char *path, int flags, ...) {
    mode_t mode = 0;
    if (flags & O_CREAT) {
        va_list ap;
        va_start(ap, flags);
        mode = (mode_t)va_arg(ap, int);
        va_end(ap);
    }
    if (path && !g_stopped && !(flags & (O_WRONLY | O_RDWR | O_CREAT))) noteOpen(path);
    return orig_open(path, flags, mode);
}

static int hook_sha_update(CC_SHA256_CTX *c, const void *data, CC_LONG len) {
    if (!g_stopped) {
        os_unfair_lock_lock(&g_lock);
        if (g_cur >= 0) {
            g_curHashed += len;
            advance();
        }
        os_unfair_lock_unlock(&g_lock);
    }
    return orig_sha_update(c, data, len);
}

static BOOL loadManifest(void) {
    NSString *file = [[NSBundle mainBundle] pathForResource:@"ONHMAssetManifest" ofType:@"json"];
    NSData *data = file ? [NSData dataWithContentsOfFile:file] : nil;
    if (!data) return NO;
    NSDictionary *manifest = [NSJSONSerialization JSONObjectWithData:data options:0 error:nil];
    NSArray *files = [manifest isKindOfClass:[NSDictionary class]] ? manifest[@"files"] : nil;
    if (![files isKindOfClass:[NSArray class]] || files.count == 0) return NO;

    unsigned char digest[CC_SHA256_DIGEST_LENGTH];
    CC_SHA256(data.bytes, (CC_LONG)data.length, digest);
    NSMutableString *sha = [NSMutableString stringWithString:@"/ONHMAssetSets/"];
    for (int i = 0; i < CC_SHA256_DIGEST_LENGTH; i++) [sha appendFormat:@"%02x", digest[i]];
    [sha appendString:@"/"];
    g_setDir = [sha copy];

    g_count = files.count;
    g_size = calloc(g_count, sizeof(uint64_t));
    g_before = calloc(g_count, sizeof(uint64_t));
    NSMutableDictionary *index = [NSMutableDictionary dictionaryWithCapacity:g_count];
    for (NSUInteger i = 0; i < g_count; i++) {
        NSDictionary *f = files[i];
        g_before[i] = g_total;
        g_size[i] = [f[@"bytes"] unsignedLongLongValue];
        g_total += g_size[i];
        if ([f[@"path"] isKindOfClass:[NSString class]]) index[f[@"path"]] = @(i);
    }
    g_index = index;
    return g_total > 0;
}

// --- UI -----------------------------------------------------------------------------------------

static UIView *g_overlay;
static UIProgressView *g_bar;
static UILabel *g_percent;
static NSTimer *g_timer;
static BOOL g_seenPreparing;
static int g_idleTicks;

static UIView *findView(UIView *v, Class cls) {
    if ([v isKindOfClass:cls]) return v;
    for (UIView *s in v.subviews) {
        UIView *found = findView(s, cls);
        if (found) return found;
    }
    return nil;
}

static UIView *findGameView(void) {
    Class cls = NSClassFromString(@"ONHMNativeGameView");
    if (!cls) return nil;
    for (UIScene *scene in UIApplication.sharedApplication.connectedScenes) {
        if (![scene isKindOfClass:[UIWindowScene class]]) continue;
        for (UIWindow *w in ((UIWindowScene *)scene).windows) {
            UIView *v = findView(w, cls);
            if (v) return v;
        }
    }
    return nil;
}

static void removeOverlay(void) {
    [g_overlay removeFromSuperview];
    g_overlay = nil;
    g_bar = nil;
    g_percent = nil;
}

static void stopAll(void) {
    removeOverlay();
    [g_timer invalidate];
    g_timer = nil;
    g_stopped = true;  // hooks pass straight through from now on
}

static NSString *gb(uint64_t bytes) { return [NSString stringWithFormat:@"%.2f", bytes / 1e9]; }

static void tick(void) {
    UIView *game = findGameView();
    BOOL preparing = NO;
    UILabel *status = nil;
    if (game) {
        Ivar ip = class_getInstanceVariable([game class], "_assetPreparing");
        Ivar is = class_getInstanceVariable([game class], "_status");
        if (ip) preparing = *((BOOL *)((__bridge void *)game + ivar_getOffset(ip))) != 0;
        if (is) status = object_getIvar(game, is);
        if (![status isKindOfClass:[UILabel class]]) status = nil;
        if ([status.text hasPrefix:@"Starting"]) preparing = NO;
    }
    if (!preparing || !status.window) {
        if (g_seenPreparing || (game && ++g_idleTicks > 100)) stopAll();
        else removeOverlay();
        return;
    }
    g_seenPreparing = YES;

    UIWindow *window = status.window;
    if (!g_overlay || g_overlay.superview != window) {
        removeOverlay();
        g_overlay = [[UIView alloc] init];
        g_overlay.userInteractionEnabled = NO;
        g_bar = [[UIProgressView alloc] initWithProgressViewStyle:UIProgressViewStyleDefault];
        g_bar.progressTintColor = [UIColor colorWithRed:0.95 green:0.75 blue:0.30 alpha:1];
        g_bar.trackTintColor = [UIColor colorWithWhite:1 alpha:0.25];
        g_percent = [[UILabel alloc] init];
        g_percent.textAlignment = NSTextAlignmentCenter;
        g_percent.textColor = status.textColor ?: UIColor.whiteColor;
        g_percent.font = [UIFont monospacedDigitSystemFontOfSize:MAX(status.font.pointSize * 0.8, 12)
                                                         weight:UIFontWeightRegular];
        [g_overlay addSubview:g_bar];
        [g_overlay addSubview:g_percent];
        [window addSubview:g_overlay];
    }
    [window bringSubviewToFront:g_overlay];

    CGRect s = [status convertRect:status.bounds toView:window];
    CGFloat width = MIN(window.bounds.size.width * 0.6, 420);
    CGFloat lineH = ceil(g_percent.font.lineHeight);
    g_overlay.frame = CGRectMake(CGRectGetMidX(s) - width / 2, CGRectGetMaxY(s) + 10, width, 12 + lineH);
    g_bar.frame = CGRectMake(0, 0, width, 4);
    g_percent.frame = CGRectMake(0, 10, width, lineH);

    os_unfair_lock_lock(&g_lock);
    uint64_t done = g_done;
    os_unfair_lock_unlock(&g_lock);
    float fraction = (float)((double)done / g_total);
    if (fraction > 1) fraction = 1;
    g_bar.progress = fraction;
    g_percent.text = [NSString stringWithFormat:@"%d %%  ·  %@ / %@ GB", (int)(fraction * 100),
                                                gb(done), gb(g_total)];
}

__attribute__((constructor)) static void onhm_progress_init(void) {
    if (!loadManifest()) {
        NSLog(@"[ONHMProgress] no usable ONHMAssetManifest.json in the bundle, staying off");
        return;
    }
    const struct mach_header *main = NULL;
    intptr_t slide = 0;
    for (uint32_t i = 0; i < _dyld_image_count(); i++) {
        const struct mach_header *h = _dyld_get_image_header(i);
        if (h->filetype == MH_EXECUTE) {
            main = h;
            slide = _dyld_get_image_vmaddr_slide(i);
            break;
        }
    }
    if (!main) return;
    struct rebinding hooks[] = {
        {"open", (void *)hook_open, (void **)&orig_open},
        {"CC_SHA256_Update", (void *)hook_sha_update, (void **)&orig_sha_update},
    };
    rebind_symbols_image((void *)main, slide, hooks, 2);
    if (!orig_open || !orig_sha_update) {
        NSLog(@"[ONHMProgress] open/CC_SHA256_Update not imported by the executable, staying off");
        g_stopped = true;
        return;
    }
    NSLog(@"[ONHMProgress] watching %lu files, %llu bytes, set %@", (unsigned long)g_count, g_total, g_setDir);
    dispatch_async(dispatch_get_main_queue(), ^{
        g_timer = [NSTimer scheduledTimerWithTimeInterval:0.1 repeats:YES block:^(NSTimer *t) { tick(); }];
        [[NSRunLoop mainRunLoop] addTimer:g_timer forMode:NSRunLoopCommonModes];
    });
}
