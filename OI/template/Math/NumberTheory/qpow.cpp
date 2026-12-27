#include "../../init.cpp"

const ll M = (1 << 23) * 7 * 17 + 1;
// const ll M = 1e9 + 7;

ll qpow(ll x, ll n, ll m = M) {
    x = (x % m + m) % m;
    ll res = 1;
    while (n) {
        if (n & 1) (res *= x) %= m;
        x = x * x % m;
        n >>= 1;
    }
    return res % m;
}

// m need to be prime
ll inv(ll x, ll m = M) {
    return qpow(x, m - 2, m);
}

vll F;
ll Cmod = M;
void initCnk(ll m = M) {
    Cmod = m;
    ll n = 1e6;
    F.assign(n + 1, 1);
    for (ll i = 1; i <= n; i++) F[i] = F[i - 1] * i % Cmod;
}

ll Cnk(ll n, ll k, ll m = Cmod) {
    if (m != Cmod) initCnk(m);
    if (k < 0 || k > n) return 0;
    return F[n] * inv(F[k] * F[n - k] % m, m) % m;
}
