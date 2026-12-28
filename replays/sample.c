#define _GNU_SOURCE
#include <errno.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/prctl.h>
#include <sys/ptrace.h>
#include <sys/uio.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <unistd.h>
#include <xxhash.h>

// Parent of a single isolated Wine instance. Hardware execution breakpoint at
// Illusion!updatePause, immediately after simulation, with no game memory writes.
typedef unsigned char byte;
enum {
    PAUSE,
    RUNDATA,
    FRAME,
    STAGE,
    WATCH,
    END,
    TITLE,
    POINTS,
    STEPS,
    CLOCK,
    BOSS,
    TIMER,
    RESULT,
    ENEMIES,
    BULLETS,
    LASERS,
    ITEMS,
    SHOTS,
    BOMB,
    IMMUNITY,
    HITAGE,
    HIT,
    INPUTS,
    NLOC
};
// ISD!! 1.30 only, in the order given by the enum. Adjust for this child image base.
static unsigned int va[NLOC] = {0x425a70, 0x9399e0, 0x945c4c, 0x978bbc, 0xa295d0, 0x9399bf,
                                0x939a63, 0xaf6e74, 0x976fa8, 0x939a64, 0xaecaf8, 0x945c18,
                                0xa28d00, 0x976fb0, 0xa4caf0, 0x945c78, 0x978bc0, 0xaecc18,
                                0x976f88, 0xa29070, 0xa4caa8, 0x8ac987, 0xa295d8};
static const int rows[5] = {128, 8192, 2048, 8192, 144};
static const int stride[5] = {56, 80, 96, 88, 56};
static byte table[5][8192 * 88];
typedef struct {
    uint64_t active, slots;
    uint32_t count, positions;
} Digest;
typedef struct {
    byte run[112], boss[288], timer[16], result[56];
    int frame, stage, steps, clock, points, hitAge;
    short immunity, bomb;
    byte watching, saved, ended, title, hit, keys, pad[6];
    Digest dig[5];
    uint16_t x87control, mxcsr;
    byte pad2[4];
} Sample;
_Static_assert(sizeof(Sample) == 640, "sample");
static void check(int ok, const char *what) {
    if (!ok) {
        perror(what);
        exit(2);
    }
}
static int gamepid(void) {
    char file[128], list[4096], name[64];
    snprintf(file, sizeof(file), "/proc/self/task/%d/children", getpid());
    FILE *f = fopen(file, "r");
    if (!f)
        return -1;
    if (!fgets(list, sizeof(list), f)) {
        fclose(f);
        return -1;
    }
    fclose(f);
    for (char *p = strtok(list, " "); p; p = strtok(NULL, " ")) {
        int pid = atoi(p);
        if (pid < 2)
            continue;
        snprintf(file, sizeof(file), "/proc/%d/comm", pid);
        f = fopen(file, "r");
        if (!f)
            continue;
        int ok = fgets(name, sizeof(name), f) && !strcasecmp(name, "Illusion.exe\n");
        fclose(f);
        if (ok)
            return pid;
    }
    return -1;
}
// Extra diagnostic on the *local sample*. The full digest remains in frames.bin.
static uint64_t attributes[3];
static void readGame(pid_t pid, Sample *s) {
    struct iovec local[25], remote[25];
    int n = 0;
    size_t size = 0;
#define ADD(dst, idx, len)                                                                               \
    do {                                                                                                 \
        local[n] = (struct iovec){(dst), len};                                                           \
        remote[n] = (struct iovec){(void *)(uintptr_t)va[idx], len};                                     \
        size += len;                                                                                     \
        n++;                                                                                             \
    } while (0)
#define FIELD(field, idx) ADD(&s->field, idx, sizeof(s->field))
    FIELD(run, RUNDATA);
    FIELD(boss, BOSS);
    FIELD(timer, TIMER);
    FIELD(result, RESULT);
    FIELD(frame, FRAME);
    FIELD(stage, STAGE);
    FIELD(steps, STEPS);
    FIELD(clock, CLOCK);
    FIELD(points, POINTS);
    FIELD(hitAge, HITAGE);
    FIELD(immunity, IMMUNITY);
    FIELD(bomb, BOMB);
    ADD(&s->watching, WATCH, 2);
    FIELD(ended, END);
    FIELD(title, TITLE);
    FIELD(hit, HIT);
    for (int i = 0; i < 5; i++)
        ADD(table[i], ENEMIES + i, rows[i] * stride[i]);
    check(process_vm_readv(pid, local, n, remote, n, 0) == (ssize_t)size, "Illusion state");
    check(s->frame > 0 && s->frame <= 144000, "replay frame");
    local[0] = (struct iovec){&s->keys, 1};
    remote[0] = (struct iovec){(void *)(uintptr_t)(va[INPUTS] + s->frame - 1), 1};
    check(process_vm_readv(pid, local, 1, remote, 1, 0) == 1, "Illusion input");
    memset(attributes, 0, sizeof attributes);
    for (int i = 0; i < 5; i++) {
        Digest *d = s->dig + i;
        for (int j = 0; j < rows[i]; j++) {
            const byte *p = &table[i][j * stride[i]];
            if (p[0] == 0)
                continue;
            d->slots = d->slots * 1099511628211ULL + (unsigned)j + 1;
            d->active = XXH3_64bits_withSeed(p, stride[i], (uint64_t)j + d->active * 1099511628211ULL);
            // Coordinates only, independently of recolouring, inactive slots, and effects.
            static const int xy[5] = {16, 24, 24, 32, 8};
            uint64_t mix =
                XXH3_64bits_withSeed(p + xy[i], 16, (uint64_t)j + d->positions * 1099511628211ULL);
            d->positions = (uint32_t)mix ^ (uint32_t)(mix >> 32);
            if (i == 1 || i == 2 || i == 4) {
                int q = (i == 4) ? 2 : i - 1;
                int color = (i == 4) ? 2 : 4;
                unsigned char sample[96];
                memcpy(sample, p, stride[i]);
                sample[color] = 0;
                attributes[q] = XXH3_64bits_withSeed(sample, stride[i],
                                                     (uint64_t)j + attributes[q] * 1099511628211ULL);
            }
            d->count++;
        }
    }
}
static void touch(const char *p) {
    FILE *f = fopen(p, "w");
    if (f)
        fclose(f);
}
int main(void) {
    setbuf(stdout, NULL);
    check(access("/dev/snd", F_OK) != 0 && getenv("WINEPREFIX") &&
              !strcmp(getenv("WINEPREFIX"), "/tmp/isd-home/wine") && getpid() < 1000,
          "test sandbox");
    check(prctl(PR_SET_CHILD_SUBREAPER, 1, 0, 0, 0) == 0, "subreaper");
    pid_t launch = fork();
    check(launch >= 0, "fork");
    if (!launch) {
        execl("/usr/bin/wine", "wine", "Illusion.exe", NULL);
        _exit(123);
    }
    for (int i = 0; i < 450 && access("/work/arm", F_OK); i++)
        usleep(40000);
    int pid = gamepid();
    if (pid < 2)
        return 3;
    int status;
    check(ptrace(PTRACE_ATTACH, pid, 0, 0) == 0, "observe own game");
    check(waitpid(pid, &status, 0) == pid && WIFSTOPPED(status), "stop");
    char maps[64], line[1024];
    snprintf(maps, sizeof(maps), "/proc/%d/maps", pid);
    FILE *view = fopen(maps, "r");
    check(view != NULL, "maps");
    unsigned long base = 0;
    while (fgets(line, sizeof(line), view))
        if (strstr(line, "Illusion.exe")) {
            unsigned long addr = strtoul(line, NULL, 16);
            if (!base || addr < base)
                base = addr;
        }
    fclose(view);
    unsigned short mz = 0;
    check(base != 0, "expected mapped Illusion.exe");
    struct iovec mine = {&mz, 2}, theirs = {(void *)base, 2};
    check(process_vm_readv(pid, &mine, 1, &theirs, 1, 0) == 2 && mz == 0x5a4d, "PE base");
    for (int i = 0; i < NLOC; i++)
        va[i] = va[i] - 0x400000 + base;
    check(ptrace(PTRACE_POKEUSER, pid, offsetof(struct user, u_debugreg[0]), (long)va[PAUSE]) == 0,
          "updatePause hardware breakpoint");
    check(ptrace(PTRACE_POKEUSER, pid, offsetof(struct user, u_debugreg[7]), 1L) == 0,
          "enable breakpoint");
    touch("/work/observing");
    FILE *draw = fopen("/work/attributes.bin", "wb");
    check(draw != NULL, "attributes");
    FILE *trace = fopen("/work/frames.bin", "wb");
    check(trace != NULL, "trace");
    setvbuf(trace, NULL, _IOFBF, 640 * 256);
    int sig = 0, last = 0, stage = -1, done = 0;
    for (;;) {
        check(ptrace(PTRACE_CONT, pid, 0, (long)sig) == 0, "resume");
        check(waitpid(pid, &status, 0) == pid, "wait");
        if (!WIFSTOPPED(status))
            break;
        sig = WSTOPSIG(status);
        if (sig != SIGTRAP)
            continue;
        siginfo_t si = {0};
        check(ptrace(PTRACE_GETSIGINFO, pid, 0, &si) == 0, "breakpoint details");
        if ((uintptr_t)si.si_addr != va[PAUSE] && si.si_code != TRAP_HWBKPT)
            continue;
        sig = 0;
        Sample s = {0};
        readGame(pid, &s);
        if (!s.watching)
            continue;
        struct user_fpregs_struct fp;
        check(ptrace(PTRACE_GETFPREGS, pid, NULL, &fp) == 0, "read FP mode");
        s.x87control = fp.cwd;
        s.mxcsr = fp.mxcsr & ~63;
        if (!last) {
            touch("/work/started");
            printf("FPU cw=%04x MXCSR control=%04x\n", s.x87control, s.mxcsr);
        }
        if (last != s.frame - 1)
            printf("gap %d -> %d\n", last, s.frame);
        last = s.frame;
        if (stage != s.run[3] || last % 5000 == 0 || last == 1) {
            stage = s.run[3];
            printf("frame=%d stage=%d clock=%d steps=%d points=%d lives=%d misses=%d bullets=%d\n", last,
                   stage, s.clock, s.steps, s.points, (signed char)s.run[5], s.run[20], s.dig[1].count);
        }
        check(fwrite(&s, sizeof s, 1, trace) == 1, "write trace");
        check(fwrite(attributes, sizeof attributes, 1, draw) == 1, "write attributes");
        if (s.ended || (signed char)s.run[5] < 0) {
            done = 1;
            fflush(trace);
            touch("/work/finished");
            printf("end frame=%d stage=%d ended=%d lives=%d input=%d\n", last, s.run[3], s.ended,
                   (signed char)s.run[5], s.keys);
            check(ptrace(PTRACE_POKEUSER, pid, offsetof(struct user, u_debugreg[7]), 0L) == 0,
                  "disable breakpoint");
            check(ptrace(PTRACE_DETACH, pid, 0, 0) == 0, "detach");
            check(waitpid(pid, &status, 0) == pid, "finish");
            break;
        }
    }
    fclose(draw);
    fclose(trace);
    printf("game status=%d observed=%d finish=%d\n", status, last, done);
    return done && WIFEXITED(status) && WEXITSTATUS(status) == 0 ? 0 : 4;
}
