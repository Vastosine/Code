// Problem : E. School Clubs https://codeforces.com/problemset/problem/1479/E
// Time    : 2026-12-25 14:58:13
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

auto G(ll n, const vll &lst) {
    ll Pn = 1, Pd = 1, Sn = 1, Sd = 1;
    auto tmp = lst;
    Unique(tmp);
    map<ll, ll> res;
    auto it = tmp.begin();
    for (ll i = 1; i < tmp.back(); i++) {
        while (*it <= i) it++;

        Pn = Pn * (2 * n - i) % M;
        Pd = Pd * (n - i) % M;
        Sn = (Pn * Sd + Pd * Sn) % M;
        Sd = Sd * Pd % M;

        if (i + 1 == *it) {
            res[i + 1] = (Sn * inv(Sd) + M - i - 1) % M;
        }
    }
    return res;
}

auto Main(int = 0) {
    szt m;
    cin >> m;
    vll a(m);
    cin >> a;
    szt n = 0;
    for (auto &i : a) n += i;
    a.push_back(n);
    auto g = G(n, a);
    szt st = 0, ed = g[n];
    a.pop_back();
    // cerr << g << "\n";
    for (auto &i : a) (st += g[i]) %= M;
    return (ed + M - st) * 2 % M;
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
