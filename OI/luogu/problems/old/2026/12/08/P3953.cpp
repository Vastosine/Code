// Problem : P3953 [NOIP 2017 提高组] 逛公园 https://www.luogu.com.cn/problem/P3953
// Time    : 2026-12-08 16:12:53
#include <algorithm>
#include <iostream>
#include <queue>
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

szt n, m, k, p;
vector<vector<pll>> e;

vll Dijkstra(int s) {
    vi vis(n + 1, 0);
    vll dis(n + 1, 1ll << 60);
    dis[s] = 0;
    priority_queue<pll> q;
    q.push({0, s});
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        if (vis[u]) continue;
        vis[u] = 1;
        for (auto [v, w] : e[u]) {
            auto nd = w + dis[u];
            if (nd < dis[v]) {
                dis[v] = nd;
                q.push({-nd, v});
            }
        }
    }
    return dis;
}

vector<vll> f;
vector<vb> vis;
vll dis;
bool exist;

ll dfs(szt u = 1, szt d = 0) {
    szt td = d - dis[u];
    if (td > k) return 0;
    if (vis[u][td]) {
        return f[u][td];
    }
    vis[u][td] = 1;
    szt ans = u == n;
    bool K = 0;
    for (auto &[v, w] : e[u]) {
        szt res = dfs(v, d + w);
        if (!~res) {
            K = 1;
            continue;
        }
        (ans += res) %= p;
    }
    if (K && ans) exist = 1;
    return f[u][td] = ans;
}

auto Main(int = 0) {
    cin >> n >> m >> k >> p;
    assign(n + 1, e);
    for (szt i = 0; i < m; i++) {
        szt u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
    }
    dis = Dijkstra(1);
    f.assign(n + 1, vll(k + 1, -1));
    vis.assign(n + 1, vb(k + 1));
    exist = 0;
    return dfs();
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << (exist ? -1 : ans) << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
