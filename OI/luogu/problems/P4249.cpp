// Problem : P4249 [WC2007] 剪刀石头布 https://www.luogu.com.cn/problem/P4249
// Time    : 2026-11-29 16:27:33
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

class MCMF {
  public:
    MCMF(szt n = 0) : n(n), e(n) {}
    
    void clear(szt N = 0) { n = N, e.assign(N, {}), to.clear(), cap.clear(), cost.clear(); }
    void reassign() { clear(n); }
    void resize(szt N) { n = N, e.resize(n); }
    szt addEdge(szt u, szt v, szt c, ll w) { add(u, v, c, w), add(v, u, 0, -w); return to.size() - 2; }
    void eraseEdge(szt id) { cap[id] = cap[id ^ 1] = 0; }

    // Run the MCMF. run with scale equally when the sign(scale) are equal.
    // i.e. scale = 0 stands for ignoring cost, scale > 0 stands for finding minimum cost, and scale < 0 stands for finding maximum cost.
    // Return {-1, 0} when it has at least one negative cycle reachable from s in the graph
    pair<szt, ll> run(szt s, szt t, ll scale = 1) {
        scale = scale ? scale > 0 ? 1 : -1 : 0;
        ll flow = 0, ans = 0;
        while (true) {
            vst in(n), cnt(n), pre(n, ~0ull);
            vll dis(n, INF);
            queue<szt> q;
            szt ncs;
            auto SPFA = [&] () {
                q.push(s), in[s] = 1, dis[s] = 0;
                while (!q.empty()) {
                    szt u = q.front();
                    q.pop();
                    in[u] = 0;
                    for (szt i : e[u]) {
                        szt v = to[i];
                        ll nd = dis[u] + cost[i] * scale;
                        if (nd < dis[v] && cap[i]) {
                            dis[v] = nd;
                            pre[v] = i;
                            cnt[v] = cnt[u] + 1;
                            if (cnt[v] >= n) return ncs = v, true;
                            if (!in[v]) q.push(v), in[v] = 1;
                        }
                    }
                }
                return false;
            };
            szt lim = INF;
            auto f = [&] (szt v) {
                szt i = pre[v];
                cap[i] -= lim;
                cap[i ^ 1] += lim;
                ans += (ll) lim * cost[i];
                return to[i ^ 1];
            };
            if (SPFA()) return {-1, 0};
            if (!~pre[t]) return {flow, ans};
            for (szt v = t; v != s; v = to[pre[v] ^ 1]) lim = min(lim, cap[pre[v]]);
            for (szt v = t; v != s; v = f(v));
            flow += lim;
        }
    }

    // Print some information or else...
    void solve() {}

    szt flowOn(szt id) const { return cap[id ^ 1]; }

  private:
    void add(szt u, szt v, szt c, ll w) {
        e[u].push_back(to.size());
        to.push_back(v);
        cap.push_back(c);
        cost.push_back(w);
    }

    szt n;
    vector<vst> e;
    vst cap, to;
    vll cost;
};

szt f(szt x) { return x * (x - 1) / 2; }
szt G(szt x) { return x * (x - 1) / 2 * (x - 2) / 3; }

auto Main(int = 0) {
    szt n;
    cin >> n;
    vector<vst> a(n, vst(n)), point(n, vst(n)), ep(n, vst(n));
    vst c(n);
    cin >> a;
    szt pre = 0;
    for (szt i = 0; i < n; i++) {
        szt sum = 0;
        for (szt j = 0; j < n; j++) {
            if (a[i][j] == 1) sum++;
        }
        pre += f(c[i] = sum);
    }
    szt s = n, t = n + 1, N = t + n * n, cnt = t;
    MCMF g(N);
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < i; j++) {
            if (a[i][j] == 2) {
                szt p = point[i][j] = ++cnt;
                g.addEdge(s, p, 1, 0);
                ep[i][j] = g.addEdge(p, i, 1, 0);
                ep[j][i] = g.addEdge(p, j, 1, 0);
            }
        }
    }
    vst e(n, (szt) -1);
    szt ans = 0;
    while (true) {
        for (szt i = 0; i < n; i++) {
            if (!~e[i] || g.flowOn(e[i])) {
                e[i] = g.addEdge(i, t, 1, c[i]++);
            }
        }
        auto [flow, res] = g.run(s, t);
        ans += res;
        if (!flow) break;
    }
    cout << G(n) - pre - ans << "\n";
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < i; j++) {
            if (a[i][j] == 2) {
                a[i][j] = g.flowOn(ep[i][j]);
                a[j][i] = g.flowOn(ep[j][i]);
            }
        }
    }
    return a;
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
