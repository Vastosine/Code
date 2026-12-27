#include "../../init.cpp"

vst primes;
vb is;
void sieve(szt n) {
    is.assign(n + 1, 1);
    is[0] = is[1] = 0;
    for (szt i = 2; i <= n; i++) {
        if (is[i]) primes.push_back(i);
        for (szt p : primes) {
            if (1ll * i * p > n) break;
            is[i * p] = 0;
            if (i % p == 0) break;
        }
    }
}