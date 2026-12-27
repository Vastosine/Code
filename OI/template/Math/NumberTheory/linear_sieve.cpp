#include "../../init.cpp"

vi lp, primes;
void sieve(szt n) {
    primes.clear(); lp.assign(n + 1, 0);
    for (szt i = 2; i <= n; i++) {
        if (!lp[i]) primes.push_back(i), lp[i] = i;
        for (szt p : primes) {
            if (p > lp[i] || i * p > n) break;
            lp[i * p] = p;
        }
    }
}