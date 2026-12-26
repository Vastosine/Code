#include "../init.cpp"
#include <cassert>

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) return x = 1, y = 0, a;
    ll x0, y0;
    ll g = exgcd(b, a % b, x0, y0);
    x = y0;
    y = x0 - a / b * y0;
    return g;
}

ll exgcdN(ll a, ll b, ll &x, ll &y) {
    ll g = exgcd(a, b, x, y);
    if (g < 0) {
        g = -g, x = -x, y = -y;
    }
    return g;
}

ll inv(ll x, ll n) {
    ll p, q;
    exgcdN(x, n, p, q);
    return (p % n + n) % n;
}

template<typename T>
ll CRT(const vector<T> &a) {
    ll n = 1;
    ll res = 0;
    for (auto &[m, x] : a) n *= m;
    for (auto &[m, x] : a) {
        __int128 p = n / m;
        __int128 tmp = inv(p, m) * p % n * x % n;
        (res += tmp) %= n;
    }
    return res;
}

template<typename T>
ll exCRT(T m1, T a1, T m2, T a2) {
    ll p, q;
    if (a1 > a2) swap(a1, a2), swap(m1, m2);
    ll g = exgcdN(m1, -m2, p, q), d = a2 - a1;
    assert(d % g == 0);
    ll M = m1 / g * m2;
    return ((a1 + (__int128) p * (d / g) % M * m1) % M % M + M) % M;
}

template<typename T>
ll exCRT(const vector<T> &a) {
    if (a.empty()) return 0;
    auto [m, cur] = a[0];
    for (szt i = 1; i < a.size(); i++) {
        auto &[u, v] = a[i];
        cur = exCRT(m, cur, u, v);
        m = m / __gcd(m, u) * u;
    }
    return cur;
}

int main() {
    szt n;
    cin >> n;
    vector<pll> a(n);
    cin >> a;
    cout << exCRT(a);
}