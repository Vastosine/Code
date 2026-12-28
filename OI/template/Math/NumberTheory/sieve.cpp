#include "../../init.cpp"

vi lp, primes, mu, phi;
void sieve(szt n) {
    primes.clear(), lp.assign(n + 1, 0), 
    mu.assign(n + 1, 0), phi.assign(n + 1, 0);
    mu[1] = phi[1] = 1;
    for (szt i = 2; i <= n; i++) {
        if (!lp[i]) primes.push_back(i), lp[i] = i, mu[i] = -1, phi[i] = i - 1;
        for (int p : primes) {
            if (p > lp[i] || i * p > n) break;
            lp[i * p] = p;
            if (p == lp[i]) {
                mu[i * p] = 0;
                phi[i * p] = phi[i] * p;
            } else {
                mu[i * p] = -mu[i];
                phi[i * p] = phi[i] * (p - 1);
            }
        }
    }
}
