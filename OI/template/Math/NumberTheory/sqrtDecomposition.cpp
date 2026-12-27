#include "../../init.cpp"

template<typename F>
ll sqrtDecomposition(szt n, F &&preSum, bool up = false) {
    ll res = 0;
    for (szt l = 0, r; l + up < n; l = r) {
        ll x = (n - up) / (l + 1) + up;
        r = (n - up) / (x - up);
        res += x * ((ll) preSum(r) - (ll) preSum(l));
    }
    if (up && n) res += preSum(n) - preSum(n - 1);
    return res;
}

template<typename T>
ll sqrtDecompositionArray(szt n, T &&preSum, bool up = false) {
    return sqrtDecomposition(n, [&] (szt n) { return n < preSum.size() ? preSum[n] : preSum.empty() ? 0 : preSum.back(); }, up);
}

szt sqrtDecompositionDefault(szt n, bool up = false) { return sqrtDecomposition(n, [] (szt n) { return n; }, up); }

int main() {
    szt n;
    cin >> n;
    cout << sqrtDecompositionDefault(n, 1);
    // vst a(n + 1);
    // for (szt i = 1; i <= n; i++) a[i] = a[i - 1] + i * i;
    // cout << sqrtDecompositionArray(n, a);
    // cout << sqrtDecomposition(n, [] (szt n) { return (__int128) n * (n + 1) * (n * 2 + 1) / 6; });
    return 0;
}