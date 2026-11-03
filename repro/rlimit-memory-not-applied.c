/*
 * setrlimit()/prlimit64() for RLIMIT_AS, RLIMIT_DATA and RLIMIT_STACK report
 * success but change nothing (linux-user/syscall.c, the comment at
 * TARGET_NR_setrlimit explains: passing them through would limit qemu's own
 * allocations).  A guest that uses `ulimit -v` to bound itself is not bounded,
 * and getrlimit() afterwards shows the old limit.
 */
#include "common.h"
#include <sys/resource.h>

int main(void)
{
    struct rlimit rl = { 256UL << 20, 256UL << 20 }, got;
    void *m;
    long r;

    r = setrlimit(RLIMIT_AS, &rl);
    CHECK("setrlimit(RLIMIT_AS, 256 MB)", r == 0, "ret=%ld", r);
    getrlimit(RLIMIT_AS, &got);
    CHECK("getrlimit(RLIMIT_AS) shows the new limit", got.rlim_cur == (256UL << 20), "cur=%lu", (unsigned long)got.rlim_cur);
    m = mmap(NULL, 512UL << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    CHECK("mmap(512 MB) fails under the 256 MB limit", m == MAP_FAILED && errno == ENOMEM, "mmap %s", m == MAP_FAILED ? strerror(errno) : "succeeded");
    return g_fail;
}
