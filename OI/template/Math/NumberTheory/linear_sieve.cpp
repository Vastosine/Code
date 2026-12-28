#include "../../init.cpp"

vi lp, primes, mu;
void sieve(szt n) {
    primes.clear(), lp.assign(n + 1, 0), mu.assign(n + 1, 0);
    mu[1] = 1;
    for (szt i = 2; i <= n; i++) {
        if (!lp[i]) primes.push_back(i), lp[i] = i, mu[i] = -1;
        for (int p : primes) {
            if (p > lp[i] || i * p > n) break;
            lp[i * p] = p;
            mu[i * p] = -mu[i] * (p != lp[i]);
        }
    }
}
