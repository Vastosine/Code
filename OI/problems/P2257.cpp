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

vi lp, primes, mu;
void sieve(szt n) {
    primes.clear(), lp.assign(n + 1, 0), mu.assign(n + 1, 0);
    mu[1] = 1;
    for (szt i = 2; i <= n; i++) {
        if (!lp[i]) primes.push_back(i), lp[i] = i, mu[i] = -1;
        for (int p : primes) {
            if (p > lp[i] || i * p > n) break;
            lp[i * p] = p;
            mu[i * p] = -mu[i] * (p != lp[i]);
        }
    }
}
vi Mu;
void getPreM(szt n) {
    Mu.assign(n + 1, 0);
    for (szt i = 1; i <= n; i++) {
        Mu[i] = Mu[i - 1] + mu[i];
    }
}

template<typename F>
ll sqrtDecomposition2D(int n, int m, F &&S) {
    ll res = 0;
    for (int l = 0, r = 0; l < min(n, m); l = r) {
        int x = n / (l + 1), y = m / (l + 1);
        r = min(n / x, m / y);
        res += (ll) x * y * (S(r) - S(l));
    }
    return res;
}

template<typename T>
ll sqrtDecomposition2DArray(int n, int m, T &&preSum) {
    return sqrtDecomposition2D(n, m, [&] (szt n) { return n < preSum.size() ? preSum[n] : preSum.empty() ? 0 : preSum.back(); });
}

vi S;
void init() {
    sieve(1e7);
    szt n = 1e7;
    S.assign(n + 1, 0);
    for (szt p : primes) {
        for (szt k = 1; k * p <= n; k++) {
            S[p * k] += mu[k];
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
