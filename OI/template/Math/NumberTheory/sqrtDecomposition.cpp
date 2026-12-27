#include "../../init.cpp"

template<typename F>
ll sqrtDecomposition(szt n, F &&preSum) {
    ll res = 0;
    for (szt l = 0, r; l < n; l = r) {
        ll x = n / (l + 1);
        r = n / x;
        res += x * (preSum(r) - preSum(l));
    }
    return res;
}

template<typename T>
ll sqrtDecomposition(szt n, const vector<T> &preSum) {
    return sqrtDecomposition(n, [&] (szt n) { return n > preSum.size() ? preSum.back() : preSum[n]; });
}

szt sqrtDecomposition(szt n) { return sqrtDecomposition(n, [] (szt n) { return n; }); }

int main() {
    szt n;
    cin >> n;
    cout << sqrtDecomposition(n, [] (szt n) { return n * (n + 1) * (n * 2 + 1) / 6; });
    return 0;
}