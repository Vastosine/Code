// Problem : P1272 [USACO02FEB] 重建道路 https://www.luogu.com.cn/problem/P1272
// Time    : 2026-12-22 08:51:38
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

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vector<vst> e;
    vst siz, fa;
    assign(n + 1, e, siz, fa);
    for (szt i = 1; i < n; i++) {
        szt u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    vst o(1, 1);
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        siz[u] = 1;
        for (szt v : e[u]) {
            if (!siz[v]) o.push_back(v), fa[v] = u;
        }
    }
    vst ro = o;
    Reverse(ro);
    vector<vst> f(n + 1, vst(m + 1, INF));
    szt ans = INF;
    for (szt u : ro) {
        f[u][1] = 0;
        f[u][0] = 1;
        for (szt v : e[u]) if (fa[v] == u) {
            for (szt i = min(m, siz[u]); i; i--) {
                for (szt j = min({m, siz[v], m - i}); j; j--) {
                    Min(f[u][i + j], f[u][i] + f[v][j]);
                }
                f[u][i] += f[v][0];
            }
            siz[u] += siz[v];
        }
        Min(ans, f[u][m] + (u != 1));
    }
    return ans;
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
