// Problem : Ex - Dye Color https://atcoder.jp/contests/abc249/tasks/abc249_h
// Time    : 2026-12-25 13:42:07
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

const int M = 998244353;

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

vll F;
ll Cmod = M;
void initCnk(ll m = M) {
    Cmod = m;
    szt n = 1e6;
    F.assign(n + 1, 1);
    for (szt i = 1; i <= n; i++) F[i] = F[i - 1] * i % Cmod;
}

ll Cnk(ll n, ll k, ll m = Cmod) {
    if (m != Cmod) initCnk(m);
    if (k < 0 || k > n) return 0;
    return F[n] * inv(F[k] * F[n - k] % m, m) % m;
}

void init() { initCnk(M); }

szt f(ll n, ll s, ll t) {
    return (Cnk(s, s - t) * (n + s - 2 * (s - t)) + Cnk(s, s - t + 1) * (2 * (s - t + 1) + n - s)) % M * inv(qpow(2, s + 1) * n) % M;
}

vst solve(szt n) {
    vst g(n + 1);
    for (szt i = 0; i < n; i++) {
        szt res = 0;
        for (szt j = 0; j <= i; j++) {
            (res += f(n, i, j) * g[j]) %= M;
        }
        res = (1 + M + g[i] - res) * inv(f(n, i, i + 1)) % M;
        g[i + 1] = res;
    }
    return g;
}

auto Main(int = 0) {
    szt n;
    cin >> n;
    // for (szt i = 0; i <= n; i++) {
    //     for (szt j = 0; j <= i + 1; j++) {
    //         cerr << f(n, i, j) * qpow(2, i + 1) % M << " ";
    //     }
    //     cerr << "\n";
    // }
    vst a(n);
    cin >> a;
    vst c(n + 1);
    for (auto x : a) c[x]++;
    auto g = solve(n);
    szt st = 0, ed = g[n];
    for (auto x : c) (st += g[x]) %= M;
    // cerr << g << "\n";
    return (ed + M - st) * inv(n) % M;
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
