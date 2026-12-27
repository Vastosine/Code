#include "../../init.cpp"

const int MRP[] = {2,325,9375,28178,450775,9780504,1795265022};

using u128 = __uint128_t;

template<typename T = ll>
T qpow(T x, T n, T m) {
    x = (x % m + m) % m;
    T res = 1;
    while (n) {
        if (n & 1) (res *= x) %= m;
        x = x * x % m;
        n >>= 1;
    }
    return res % m;
}

bool MillerRabin(szt n) {
    if (n < 3 || !(n & 1)) return n == 2;
    szt u = n - 1, t = 0;
    while (!(u & 1)) t++, u /= 2;
    auto test = [&] (szt a) {
        auto x = qpow<u128>(a, u, n);
        if (!x || x == 1 || x == n - 1) return true;
        for (szt i = 0; i < t; i++, x = x * x % n) {
            if (x == n - 1) return true;
            if (x != 1 && x != n - 1 && x * x % n == 1) return false;
        }
        return false;
    };
    for (szt a : MRP) {
        a %= n;
        if (!test(a)) return false;
    }
    return true;
}

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

szt PollardRho(szt n) {
    if (MillerRabin(n)) return n;
    if (!(n & 1)) return 2;
    static const szt R = 127;
    auto solve = [&] () {
        szt c = rng() % (n - 1) + 1, s = 0, t = 0, g = 1;
        auto f = [&] (u128 x) { return (x * x % n + c) % n; };
        auto mul = [&] (u128 x, u128 y) { return (x * y) % n; };
        for (szt r = 1; ; r <<= 1, s = t) {
            szt val = 1;
            for (szt i = 1; i <= r; i++) {
                t = f(t);
                val = mul(val, t > s ? t - s : s - t);
                if (i % R == 0 || i == r) {
                    g = gcd(val, n);
                    if (g > 1) return g;
                }
            }
        }
    };
    szt res;
    while ((res = solve()) == n);
    return res;
}

vst factorize(szt n) {
    vst f;
    if (n <= 1) return {n};
    vst o(1, n);
    for (szt i = 0; i < o.size(); i++) {
        szt x = o[i];
        if (x == 1) continue;
        szt d = PollardRho(x);
        if (d == x) f.push_back(x);
        else o.push_back(x / d), o.push_back(d);
    }
    Sort(f);
    return f;
}

int main() {
    rng.seed(time(0));
    szt n;
    cin >> n;
    while (n--) {
        szt x;
        cin >> x;
        szt res = factorize(x).back();
        if (res == x) cout << "Prime\n";
        else cout << res << "\n";
    }
}