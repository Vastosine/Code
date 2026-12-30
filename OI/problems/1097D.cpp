// Problem : D. Makoto and a Blackboard https://codeforces.com/problemset/problem/1097/D
// Time    : 2026-12-30 15:32:18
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

vector<pst> split(szt n) {
    vector<pst> res;
    for (szt p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            szt c = 0;
            while (n % p == 0) n /= p, c++;
            res.push_back({p, c});
            // push_back(p);
        }
    }
    if (n > 1) res.push_back({n, 1});
    return res;
}

const ll M = 1e9 + 7;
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

szt P(szt p, szt c, szt k) {
    vst f(c + 1);
    f[c] = 1;
    while (k--) for (szt i = c; i; i--) {
        szt v = f[i] * inv(i + 1) % M;
        (f[i - 1] += v * (i) % M) %= M;
        f[i] = v;
    }
    szt res = 0;
    for (szt i = 0, cur = 1; i <= c; i++, (cur *= p % M) %= M) {
        (res += cur * f[i] % M) %= M;
    }
    return res;
}

auto Main(int = 0) {
    szt n, k;
    cin >> n >> k;
    szt res = 1;
    for (auto &[p, c] : split(n)) {
        szt tmp = P(p, c, k);
        // cerr << tmp << "\n";
        (res *= tmp) %= M;
    }
    return res;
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