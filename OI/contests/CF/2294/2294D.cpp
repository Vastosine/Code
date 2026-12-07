// Problem : D. Drama https://codeforces.com/contest/2294/problem/D
// Time    : 2026-12-05 22:35:15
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
template<typename T> void Unique(vector<T> &a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}

auto Main(int = 0) {
    szt n;
    cin >> n;
    vst a(n);
    cin >> a;
    const szt T = 1 << 7;
    vst c(T);
    szt s = 0;
    Sort(a);
    for (szt i : a) s |= i;
    vst f(T, INF);
    f[0] = 0;
    vst o(1, 0);
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        for (szt j : a) {
            if (f[u | j] == INF) f[u | j] = f[u] + 1, o.push_back(u | j);
        }
    }
    szt ans = n;
    for (szt b = 0; b < 7; b++) {
        if (!(s & (1 << b))) continue;
        szt cnt = 0, x = 0;
        for (szt i : a) {
            if ((i >> b) & 1) {
                cnt++;
                x |= i;
            }
        }
        for (szt i = 0; i < T; i++) {
            if (!((i >> b) & 1) && ((x | i) >> (b + 1)) == (s >> (b + 1))) {
                Min(ans, f[i] + cnt);
            }
        }
    }
    return n - ans;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
