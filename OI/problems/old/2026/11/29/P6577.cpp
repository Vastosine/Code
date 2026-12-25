// Problem : P6577 【模板】二分图最大权完美匹配 https://www.luogu.com.cn/problem/P6577
// Time    : 2026-11-29 10:28:40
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

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vector<vll> e(n + 1, vll(n + 1, -INF));
    vb vx, vy;
    vll lx(n + 1, -INF), ly, slack;
    vst px, py, pre;
    assign(n + 1, ly, px, py, pre);

    while (m--) {
        szt u, v;
        ll w;
        cin >> u >> v >> w;
        e[u][v] = w;
        Max(lx[u], w);
    }

    auto aug = [&] (szt v) {
        while (v) {
            szt tmp = px[pre[v]];
            px[pre[v]] = v;
            py[v] = pre[v];
            v = tmp;
        }
    };

    auto bfs = [&] (szt s) {
        queue<szt> q;
        slack.assign(n + 1, INF);
        assign(n + 1, vx, vy);
        q.push(s);
        while (true) {
            while (!q.empty()) {
                szt u = q.front();
                q.pop();
                vx[u] = 1;
                for (szt v = 1; v <= n; v++) {
                    if (!vy[v] && lx[u] + ly[v] - e[u][v] < slack[v]) {
                        slack[v] = lx[u] + ly[v] - e[u][v];
                        pre[v] = u;
                        if (!slack[v]) {
                            vy[v] = 1;
                            if (!py[v]) return aug(v);
                            else q.push(py[v]);
                        }
                    }
                }
            }
            ll d = INF;
            for (szt i = 1; i <= n; i++) if (!vy[i]) Min(d, slack[i]);
            for (szt i = 1; i <= n; i++) {
                if (vx[i]) lx[i] -= d;
                if (vy[i]) ly[i] += d;
                else slack[i] -= d;
            }
            for (szt v = 1; v <= n; v++) {
                if (!vy[v] && !slack[v]) {
                    vy[v] = 1;
                    if (!py[v]) return aug(v);
                    else q.push(py[v]);
                }
            }
        }
    };
    for (szt i = 1; i <= n; i++) bfs(i);
    ll sum = 0;
    for (szt i = 1; i <= n; i++) sum += e[i][px[i]];
    cout << sum << "\n";
    for (szt i = 1; i <= n; i++) cout << py[i] << " ";
    return "";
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
