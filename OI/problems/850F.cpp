// Problem : F. Rainbow Balls https://codeforces.com/problemset/problem/850/F
// Time    : 2026-12-25 09:38:00
#include <algorithm>
#include <iostream>
#include <map>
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

const int M = 1e9 + 7;

ll qpow(ll x, ll n, int m = M) {
    x = (x % m + m) % m;
    ll res = 1;
    while (n) {
        if (n & 1) (res *= x) %= m;
        x = x * x % m;
        n >>= 1;
    }
    return res % m;
}

// m need to be prime
ll inv(ll x, int m = M) {
    return qpow(x, m - 2, m);
}

vst solve(szt n, szt m) {
    vst g(m + 1);
    for (szt i = 1; i < m; i++) {
        (g[i + 1] = inv(n - i) + 2 * g[i] + M - g[i - 1]) %= M;
    }
    return g;
}

auto Main(int = 0) {
    szt n;
    cin >> n;
    vst a(n);
    cin >> a;
    szt sum = 0;
    for (auto &x : a) sum += x;
    auto g = solve(sum, min(sum, (szt) 1e5));
    szt st = 0;
    for (auto &x : a) (st += g[x]) %= M;
    // auto G = [&] (szt n) {
    //     vst f(2);
    //     for (szt i = 1; i < n; i++) {
    //         f[!(i & 1)] = (inv(sum - i) + 2 * f[i & 1] + M - f[!(i & 1)]) % M;
    //     }
    //     return f[n & 1];
    // };
    // cerr << g << " " << G(sum);
    return (sum - 1 + M - st) * (sum - 1) % M;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
