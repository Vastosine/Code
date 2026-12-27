#include "linear_sieve.cpp"

template<typename F>
ll sqrtDecomposition(szt n, F &&S, bool up = false) {
    ll res = 0;
    for (szt l = 0, r; l + up < n; l = r) {
        ll x = (n - up) / (l + 1) + up;
        r = (n - up) / (x - up);
        res += x * ((ll) S(r) - (ll) S(l));
    }
    if (up && n) res += S(n) - S(n - 1);
    return res;
}

template<typename T>
ll sqrtDecompositionArray(szt n, T &&preSum, bool up = false) {
    return sqrtDecomposition(n, [&] (szt n) { return n < preSum.size() ? preSum[n] : preSum.empty() ? 0 : preSum.back(); }, up);
}

ll eFunction(ll x) { return x == 1; }
ll idFunction(ll x) { return x; }
ll muFunction(ll x) {
    ll res = 1;
    while (x > 1) {
        szt p = lp[x];
        x /= p;
        if (x % p == 0) return 0;
        res = -res;
    }
    return res;
}

vi preM;
void getPreM(szt n) {
    preM.assign(n + 1, 0);
    for (szt i = 1; i <= n; i++) {
        preM[i] = preM[i - 1] + muFunction(i);
    }
}

szt sqrtDecompositionDefault(szt n, bool up = false) { return sqrtDecomposition(n, [] (szt n) { return n; }, up); }

template<typename F>
ll sqrtDecomposition2D(szt n, szt m, F &&S) {
    ll res = 0;
    for (szt l = 0, r = 0; l < min(n, m); l = r) {
        ll x = n / (l + 1), y = m / (l + 1);
        r = min(n / x, m / y);
        res += x * y * (S(r) - S(l));
    }
    return res;
}

template<typename T>
ll sqrtDecomposition2DArray(szt n, szt m, T &&preSum) {
    return sqrtDecomposition2D(n, m, [&] (szt n) { return n < preSum.size() ? preSum[n] : preSum.empty() ? 0 : preSum.back(); });
}

int main() {
    getPreM(1e7);
    szt n;
    cin >> n;
    while (n--) {
        szt x, y;
        cin >> x >> y;
        cout << sqrtDecomposition2DArray(x, y, preM) << "\n";
    }
    return 0;
}