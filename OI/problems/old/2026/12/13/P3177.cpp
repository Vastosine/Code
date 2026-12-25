// Problem : P3177 [HAOI2015] 树上染色 https://www.luogu.com.cn/problem/P3177
// Time    : 2026-12-13 20:22:27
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
    szt n, k;
    cin >> n >> k;
    Min(k, n - k);
    vector<vector<pst>> e(n + 1);
    for (szt i = 1; i < n; i++) {
        szt u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }
    vst o(1, 1), siz(n + 1), fa(n + 1, -1);
    fa[1] = 0;
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        for (auto &[v, w] : e[u]) {
            if (!~fa[v]) fa[v] = u, o.push_back(v);
        }
    }
    vst ro = o;
    reverse(ro.begin(), ro.end());
    vector<vll> f(n + 1, vll(n + 1, -INF));
    for (auto &u : ro) {
        siz[u]++;
        siz[fa[u]] += siz[u];
        f[u][0] = f[u][1] = 0;
        szt cur = 1;
        for (auto &[v, w] : e[u]) if (fa[v] == u) {
            for (szt i = min(cur, k); ~i; i--) {
                for (szt x = min(siz[v], k - i); ~x && n + x >= k + siz[v]; x--) if (f[v][x] >= 0) {
                    Max(f[u][i + x], f[u][i] + f[v][x] + (ll) (w * (x * (k - x) + (siz[v] - x) * (n + x - k - siz[v]))));
                }
            }
            cur += siz[v];
        }
    }
    return f[1][k];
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
