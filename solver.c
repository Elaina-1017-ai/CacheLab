/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);
    int s = 1;
    int E = 1;
    int min_k_global = 100;
    int s_guess;
    for (s_guess = 1; s_guess <= 9; s_guess++) {
        uint32_t S = 1u << (s_guess + b);
        int min_k = 100;
        int t;
        for (t = 0; t < 5; t++) {
            cache_flush();
            int k;
            for (k = 1; k <= 20; k++) {
                cache_flush();
                int i;
                for (i = 0; i <= k; i++) {
                    cache_load(i * S);
                }
                if (!cache_load(0)) {
                    break;
                }
            }
            if (k < min_k) min_k = k;
        }
        if (min_k < min_k_global) {
            min_k_global = min_k;
            E = min_k;
            s = s_guess;
        }
    }
    int policy = POLICY_LRU;
    if (E > 1) {
        uint32_t S = 1u << (s + b);
        int lru_match = 1;
        int fifo_match = 1;
        int t;
        for (t = 0; t < 30; t++) {
            cache_flush();
            int i;
            for (i = 0; i < E; i++) {
                cache_load(i * S);
            }
            cache_load(0);
            cache_load(E * S);
            int h1 = cache_load(1 * S);
            int h0 = cache_load(0);
            if (h1 != 0 || h0 != 1) lru_match = 0;
            if (h1 != 1 || h0 != 0) fifo_match = 0;
            if (!lru_match && !fifo_match) break;
        }
        if (lru_match) {
            policy = POLICY_LRU;
        } else if (fifo_match) {
            policy = POLICY_FIFO;
        } else {
            policy = POLICY_RANDOM;
        }
    }
    report(b, s, E, policy, write_allocate);
}
