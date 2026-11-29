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
    szt N = 2 * n + 1;
    vector<vst> e(N);
    vst to, cap;
    vll val(N), slack(n + 1), w;
    auto addEdge = [&] (szt u, szt v, ll W) {
        auto add = [&] (szt u, szt v, szt c, ll W) {
            e[u].push_back(to.size());
            to.push_back(v);
            cap.push_back(c);
            w.push_back(W);
        };
        add(u, v, 1, W);
        add(v, u, 0, W);
    };
    while (m--) {
        szt u, v;
        ll x;
        cin >> u >> v >> x;
        addEdge(u, v + n, x);
    }
    for (szt s = 1; s <= n; s++) {
        val[s] = -INF;
        for (szt i : e[s]) {
            Max(val[s], w[i]);
        }
    }
    vb used(N), vis;
    vst o, pre(N);
    for (szt s = 1; s <= n; s++) {
        auto search = [&] (szt s) {
            pre[s] = (szt) -1;
            vis.assign(N, 0);
            o.assign(1, s);
            vis[s] = 1;
            for (szt i = 0; i < o.size(); i++) {
                szt u = o[i];
                for (szt j : e[u]) {
                    if (szt v = to[j]; cap[j] && w[j] == val[u] + val[v] && !vis[v]) {
                        o.push_back(v);
                        pre[v] = j;
                        vis[v] = 1;
                        if (v > n && !used[v]) return v;
                    }
                }
            }
            return s;
        };
        auto aug = [&] (szt v) {
            used[s] = used[v] = 1;
            while (s != v) {
                szt id = pre[v];
                cap[id]--;
                cap[id ^ 1]++;
                v = to[id ^ 1];
            }
        };
        szt v;
        while ((v = search(s)) == s) {
            slack.assign(n + 1, INF);
            for (szt u = 1; u <= n; u++) {
                if (vis[u]) for (szt i : e[u]) {
                    szt x = to[i];
                    Min(slack[x - n], val[u] + val[x] - w[i]);
                }
            }
            ll minus = INF;
            for (szt i = 1; i <= n; i++) {
                if (!vis[i + n]) Min(minus, slack[i]);
            }
            for (szt i = 1; i <= n * 2; i++) {
                if (vis[i]) val[i] += minus * (i <= n ? -1 : 1);
            }
        }
        aug(v);
    }
    ll ans = 0;
    for (szt i = 1; i <= n * 2; i++) ans += val[i];
    cout << ans << "\n";
    for (szt i = 1; i <= n; i++) {
        for (szt j : e[i + n]) {
            if (cap[j]) {
                cout << to[j] << " ";
                break;
            }
        }
    }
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
