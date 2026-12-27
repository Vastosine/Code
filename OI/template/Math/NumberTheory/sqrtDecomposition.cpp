#include "../../init.cpp"

template<typename F>
ll sqrtDecomposition(szt n, F &&preSum) {
    ll res = 0;
    for (szt l = 0, r; l < n; l = r) {
        ll x = n / (l + 1);
        r = n / x;
        res += x * ((ll) preSum(r) - (ll) preSum(l));
    }
    return res;
}

template<typename T>
ll sqrtDecompositionArray(szt n, T &&preSum) {
    return sqrtDecomposition(n, [&] (szt n) { return n >= preSum.size() ? preSum.back() : preSum.empty() ? 0 : preSum[n]; });
}

szt sqrtDecomposition(szt n) { return sqrtDecomposition(n, [] (szt n) { return n; }); }

int main() {
    szt n;
    cin >> n;
    // vst a(n + 1);
    // for (szt i = 1; i <= n; i++) a[i] = a[i - 1] + i * i;
    // cout << sqrtDecompositionArray(n, a);
    cout << sqrtDecomposition(n, [] (szt n) { return (__int128) n * (n + 1) * (n * 2 + 1) / 6; });
    return 0;
}