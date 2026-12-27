// Problem : P2257 YY的GCD https://www.luogu.com.cn/problem/P2257
// Time    : 2026-12-27 20:13:39
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std; typedef long long ll; typedef vector<bool> vb; typedef vector<int> vi; typedef vector<ll> vll; typedef pair<int, int> pii; typedef pair<ll, ll> pll;
typedef unsigned long long szt; typedef vector<szt> vst; typedef pair<szt, szt> pst;
[[maybe_unused]] const ll INF = 1ll << 60; [[maybe_unused]] const int inf = 0x3fffffff;
template<typename A, typename B> istream &operator>>(istream &in, pair<A, B> &a) { return in >> a.first >> a.second; }
template<typename T> istream &operator>>(istream &in, vector<T> &a) { for (T &x : a) in >> x; return in; }
template<typename T> ostream &operator<<(ostream &out, const vector<T> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? " " : "") << a[i]; return out; }
template<typename T> ostream &operator<<(ostream &out, const vector<vector<T>> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? "\n" : "") << a[i]; return out; }
template<typename T> void Sort(vector<T> &a) { sort(a.begin(), a.end()); }
template<typename T, typename C> void Sort(vector<T> &a, C cmp) { sort(a.begin(), a.end(), cmp); }
template<typename T> void Unique(T &&a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename T> void Reverse(T &&a) { reverse(a.begin(), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }

vi lp, primes;
void sieve(szt n = 1e7) {
    primes.clear(); lp.assign(n + 1, 0);
    for (szt i = 2; i <= n; i++) {
        if (!lp[i]) primes.push_back(i), lp[i] = i;
        for (szt p : primes) {
            if (p > lp[i] || i * p > n) break;
            lp[i * p] = p;
        }
    }
}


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
vll S;
void init() {
    sieve(1e7);
    szt n = 1e7;
    S.assign(n + 1, 0);
    for (szt p : primes) {
        for (szt k = 1; k * p <= n; k++) {
            S[p * k] += muFunction(k);
        }
    }
    for (szt i = 1; i <= n; i++) S[i] += S[i - 1];
}

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    return sqrtDecomposition2DArray(n, m, S);
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; int C = 1; init();
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
