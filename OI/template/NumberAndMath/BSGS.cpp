#include "qpow.cpp"
#include "exgcd.cpp"

szt pBSGS(szt g, szt x, szt m) {
    g %= m, x %= m;
    szt B = sqrt(m) + 1;
    unordered_map<szt, szt> T;
    T.reserve(2 * B + 10);
    for (szt i = 0, y = x; i <= B; i++, y = y * g % m) {
        T[y] = i;
    }
    szt base = qpow(g, B, m);
    for (szt i = 1, y = base; i <= B; i++, y = y * base % m) {
        if (auto it = T.find(y); it != T.end()) return i * B - it->second;
    }
    return -1;
}

szt exBSGS(szt g, szt x, szt m) {
    g %= m, x %= m;
    if (x == 1) return 0;
    szt k = 0, extra = 1, d = 1, tmp, y = 1;
    while ((tmp = __gcd(g, m / d)) != 1) {
        k++;
        if ((y = y * g % m) == x) return k;
        if (x / d % tmp) return -1;
        extra = extra * g / tmp % m;
        d = d * tmp;
    }
    x /= d, m /= d;
    szt res = pBSGS(g, x * Inv(extra, m), m);
    return ~res ? res + k : res;
}

ll pBSGS(ll x) { return pBSGS(3, x, M); }

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    szt m, g, x;
    while (cin >> g >> m >> x && m) {
        szt ans = exBSGS(g, x, m);
        if (~ans) cout << ans << "\n", assert(qpow(g, ans, m) == (ll) (x % m));
        else cout << "No Solution\n";
    }
    return 0;
}
