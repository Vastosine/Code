// Problem : C. Good Contest https://codeforces.com/gym/745339/problem/C
// Time    : 2026-12-31 12:27:49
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

const ll M = 998244353;

ll qpow(ll x, ll n, ll m = M) {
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
ll inv(ll x, ll m = M) {
    return qpow(x, m - 2, m);
}
vll F;
ll Cmod = M;
void initCnk(ll m = M) {
    Cmod = m;
    ll n = 1e6;
    F.assign(n + 1, 1);
    for (ll i = 1; i <= n; i++) F[i] = F[i - 1] * i % Cmod;
}

ll Cnk(ll n, ll k, ll m = Cmod) {
    if (m != Cmod) initCnk(m);
    if (k < 0 || k > n) return 0;
    if ((szt) n >= F.size()) {
        k = min(k, n - k);
        szt p = 1, q = 1;
        for (ll i = 0; i < k; i++) {
            (p *= (n - i) % M) %= M;
            (q *= (i + 1) % M) %= M;
        }
        return p * inv(q) % M;
    }
    return F[n] * inv(F[k] * F[n - k] % m, m) % m;
}

szt n;
vector<pst> a;
vector<map<szt, szt>> dp;

bool in(const pst &p, szt x) { return x <= p.second && x >= p.first; }

szt f(szt x, szt y) {
    if (auto it = dp[x].find(y); it != dp[x].end()) return it->second;
    if (!in(a[x], y)) {
        if (y > a[x].second) y = a[x].second;
        else return 0;
    }
    if (!x) return 1;
    szt l = a[x].first - 1 + x, k = x;
    while (k && y <= a[k].second) k--;
    szt u = k + min(y, a[k].second + 1);
    szt p = max(u, l);
    if (p == x + y) p--;
    szt res = 0;
    for (szt i = min(x, p); ~i; i--) {
        if (p <= i + y) (res += f(i, p - i) * Cnk(x - i + y - (p - i), x - i) % M) %= M;
        if (i == k) break;
    }
    return dp[x][y] = res;
}

auto Main(int = 0) {
    initCnk();
    cin >> n;
    a.assign(n, {});
    dp.assign(n + 1, {});
    cin >> a;
    szt Q = 1;
    for (auto &[l, r] : a) {
        (Q *= r - l + 1) %= M;
    }
    a.push_back({a.back().first, a.back().first});
    Reverse(a);
    for (szt i = 1; i <= n; i++) {
        Max(a[i].first, a[i - 1].first);
    }
    for (szt i = n; i; i--) {
        Min(a[i - 1].second, a[i - 1].second);
    }
    // a.push_back(a[n - 1]);
    szt ans = f(n, a[n].second);
    // cerr << ans << "\n";
    return ans * inv(Q) % M;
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
