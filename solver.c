#include "solver.h"

/* A complete second-pass hit sequence means all blocks fit together. */
static int all_fit(int count, unsigned stride)
{
    cache_flush();
    for (int i = 0; i < count; ++i)
        cache_load(i * stride);
    for (int i = 0; i < count; ++i)
        if (!cache_load(i * stride))
            return 0;
    return 1;
}

void solve(void)
{
    int b = 0;
    cache_flush();
    cache_load(0);
    while (cache_load(1u << b))
        ++b;

    unsigned stride = 1u << (b + 9);
    int E = 1;
    while (all_fit(E + 1, stride))
        ++E;

    int s = 0;
    while (all_fit(E + 1, 1u << (b + s)))
        ++s;

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);
    int policy = POLICY_LRU;
    if (E > 1) {
        int lru_possible = 1, fifo_possible = 1;
        for (int trial = 0; trial < 128 && (lru_possible || fifo_possible); ++trial) {
            cache_flush();
            for (int i = 0; i < E; ++i)
                cache_load(i * stride);
            cache_load(0);
            cache_load(E * stride);
            /* FIFO evicts block 0, LRU evicts block 1. */
            int target = trial % 2;
            int hit = cache_load(target * stride);
            if (hit != (target == 0))
                lru_possible = 0;
            if (hit != (target == 1))
                fifo_possible = 0;
        }
        policy = lru_possible ? POLICY_LRU :
                 fifo_possible ? POLICY_FIFO : POLICY_RANDOM;
    }
    report(b, s, E, policy, write_allocate);
}
