// Problem : C. Mike and Foam https://codeforces.com/problemset/problem/547/C
// Time    : 2026-12-28 10:24:21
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
void init() {}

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

ll f(ll x) { return x * (x - 1) / 2; }

auto Main(int = 0) {
    szt n, q;
    cin >> n >> q;
    vst a(n);
    cin >> a;
    szt N = *max_element(a.begin(), a.end());
    vb vis(N + 1);
    vector<vst> D(N + 1);
    for (szt x : a) vis[x] = 1;
    for (szt i = 1; i <= N; i++) {
        for (szt j = i; j <= N; j += i) {
            if (vis[j]) D[j].push_back(i);
        }
    }
    sieve(N);
    vb in(n);
    vll c(N + 1);
    ll res = 0;
    while (q--) {
        szt x;
        cin >> x;
        x--;
        int dx = in[x] ? -1 : 1;
        in[x] = !in[x];
        for (szt d : D[a[x]]) {
            res += (f(c[d] + dx) - f(c[d])) * mu[d];
            c[d] += dx;
        }
        cout << res << "\n";
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        // cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
