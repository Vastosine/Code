// Problem : P2304 [NOI2015] 小园丁与老司机 https://www.luogu.com.cn/problem/P2304
// Time    : 2026-11-30 16:29:32
#include <algorithm>
#include <iostream>
#include <map>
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

class HLPP {
  public:
    // 0-index
    HLPP(szt n) : n(n), e(n) {}

    void resize(szt N) { n = N, e.resize(n); }
    void reassign() { clear(n); }
    void clear(szt N = 0) { n = N; e.assign(N, {}); to.clear(); cap.clear(); }
    szt addEdge(szt u, szt v, szt c) { add(u, v, c); add(v, u, 0); return to.size() - 2; }
    void eraseEdge(szt id) { cap[id] = cap[id ^ 1] = 0; }

    // Run the HLPP, return the max flow.
    szt run(szt s, szt t) {
        vst dis(n, ~0ull), gap(n * 2);
        auto bfs = [&] () {
            dis[t] = 0;
            vst o(1, t);
            for (szt i = 0; i < o.size(); i++) {
                szt u = o[i];
                gap[dis[u]]++;
                for (szt j : e[u]) {
                    if (szt v = to[j]; !~dis[v] && cap[j ^ 1]) {
                        o.push_back(v), dis[v] = dis[u] + 1;
                    }
                }
            }
        };
        bfs();
        if (!~dis[s]) return 0;
        dis[s] = n;
        vst excess(n), cur(n);
        vb active(n);
        vector<vst> bucket(n * 2);
        excess[s] = INF;
        szt h = 0;
        auto activate = [&] (szt u) { 
            if (!active[u] && u != s && u != t) {
                active[u] = true; 
                bucket[dis[u]].push_back(u);
                h = max(h, dis[u]);
            }
        };
        // Return weather u has excess.
        auto push = [&] (szt u) {
            for (; cur[u] < e[u].size(); cur[u]++) {
                if (szt i = e[u][cur[u]], v = to[i]; ~dis[v] && dis[v] < dis[u] && cap[i]) {
                    szt stream = min(excess[u], cap[i]);
                    if (v != s) excess[v] += stream;
                    if (u != s) excess[u] -= stream;
                    cap[i] -= stream;
                    cap[i ^ 1] += stream;
                    activate(v);
                    if (!excess[u]) return false;
                }
            }
            return true;
        };
        push(s);
        while (h) {
            if (!h) break;
            szt u = bucket[h].back();
            active[u] = false;
            bucket[h].pop_back();
            while (push(u)) {
                szt d = dis[u];
                cur[u] = 0;
                if (gap[d] == 1) {
                    for (szt i = 0; i < n; i++) {
                        if (dis[i] < n && dis[i] >= d) {
                            gap[dis[i]]--;
                            dis[i] = n + 1;
                            gap[dis[i]]++;
                            cur[i] = 0;
                        }
                    }
                } else {
                    gap[d]--;
                    d = 2 * n - 1;
                    for (szt i : e[u]) {
                        if (szt v = to[i]; cap[i] && u != v && ~dis[v]) {
                            d = min(d, dis[v] + 1);
                        }
                    }
                    gap[d]++;
                    dis[u] = d;
                }
                
            }
            while (h && bucket[h].empty()) h--;
        }
        return excess[t];
    }

    szt flowOn(szt id) const { return cap[id ^ 1]; }

  protected:
    // Add single edge
    void add(szt u, szt v, szt c) { e[u].push_back(to.size()); to.push_back(v); cap.push_back(c); };

    szt n;
    vector<vst> e;
    vst cap;
    vst to;
};

class BoundFlow : private HLPP {
  public:
    // 0-index
    BoundFlow(size_t n) : HLPP(n + 2), n(n), d(n) {}

    size_t addEdge(size_t u, size_t v, szt l, szt r) {
        size_t id = HLPP::addEdge(u, v, r - l);
        d[v] += l, d[u] -= l;
        return id;
    }

    bool feasible() {
        size_t S = n, T = n + 1;
        szt sum = 0;
        vst e;
        for (size_t u = 0; u < n; u++) {
            if (d[u] > 0) e.push_back(HLPP::addEdge(S, u, (szt) d[u])), sum += (szt) d[u];
            if (d[u] < 0) e.push_back(HLPP::addEdge(u, T, (szt) -d[u]));
        }
        auto res = HLPP::run(S, T);
        for (size_t i : e) HLPP::eraseEdge(i);
        return res == sum;
    }

    pair<bool, szt> feasible(size_t s, size_t t) {
        size_t e = HLPP::addEdge(t, s, INF);
        bool allow = feasible();
        szt flow = flowOn(e);
        HLPP::eraseEdge(e);
        return {allow, flow};
    }

    // mode = 0 : Maximum feasible flow. 
    // mode = 1 : Minimum feasible flow.
    // caution for negative return when mode is 1.
    pair<bool, ll> run(size_t s, size_t t, bool mode = 0) {
        auto [allow, flow] = feasible(s, t);
        if (!allow) return {allow, flow};
        return {allow, (ll) flow + (mode ? -(ll) HLPP::run(t, s) : (ll) HLPP::run(s, t))};
    }

    szt flowOn(size_t id) const { return HLPP::flowOn(id); }
    void clear(size_t N = 0) { n = N, d.assign(n, 0), HLPP::clear(n + 2); }
    void resize(size_t N) { n = N, d.assign(n, 0), HLPP::resize(n + 2); }
    void reassign() { clear(n); }
  private:
    size_t n;
    vll d;
};

auto Main(int = 0) {
    szt n;
    cin >> n;
    szt N = n + 1;
    struct Point {
        ll x, y;
        szt id;
        ll LU() { return x + y; }
        ll RU() { return x - y; }
        bool operator<(const Point &p) const { return pll{y, x} < pll{p.y, p.x}; }
    };
    vector<Point> a(N);
    for (szt i = 1; i <= n; i++) cin >> a[i].x >> a[i].y, a[i].id = i;
    Sort(a);
    map<ll, vst> lu, ru, up;
    for (szt i = 0; i <= n; i++) {
        lu[a[i].LU()].push_back(i);
        ru[a[i].RU()].push_back(i);
        up[a[i].x].push_back(i);
    }
    for (auto &[u, v] : lu) Sort(v);
    for (auto &[u, v] : ru) Sort(v);
    for (auto &[u, v] : up) Sort(v);
    vector<vst> e(N);
    for (szt i = 0; i <= n; i++) {
        auto f = [&] (const vst &p) {
            auto it = upper_bound(p.begin(), p.end(), i, [&] (auto u, auto v) {
                return a[u].y < a[v].y;
            });
            if (it != p.end()) e[i].push_back(*it);
        };
        f(up[a[i].x]);
        f(lu[a[i].LU()]);
        f(ru[a[i].RU()]);
    }
    vector<vst> f(2, vst(N));
    vector<vector<vst>> pre(2, vector<vst>(N));
    f[0][0] = 1;
    // vst premax(N), sufmax(N);
    for (szt l = 0, r = 0; l <= n; l = ++r) {
        while (r < n && a[r + 1].y == a[r].y) r++;
        // for (szt j = l; j <= r; j++) premax[j] = sufmax[j] = f[0][j];
        // for (szt j = l + 1; j <= r; j++) premax
        for (szt u = l; u <= r; u++) {
            szt pm = u == l ? 0 : *max_element(f[0].begin() + l, f[0].begin() + u);
            szt sm = u == r ? 0 : *max_element(f[0].begin() + u + 1, f[0].begin() + r + 1);
            f[1][u] = max({f[0][u], pm ? pm + u - l : 0, sm ? sm + r - u : 0});
            if (f[0][u] == f[1][u]) pre[1][u].push_back(u);
            if (pm + u - l == f[1][u]) for (szt j = l; j < u; j++) {
                if (f[0][j] == pm) pre[1][u].push_back(j);
            }
            if (sm + r - u == f[1][u]) for (szt j = u + 1; j <= r; j++) {
                if (f[0][j] == sm) pre[1][u].push_back(j);
            }
            
            if (!f[1][u]) continue;

            for (szt v : e[u]) {
                if (f[1][u] + 1 > f[0][v]) {
                    f[0][v] = f[1][u] + 1;
                    pre[0][v].clear();
                }
                if (f[1][u] + 1 == f[0][v]) {
                    pre[0][v].push_back(u);
                }
            }
        }
    }
    auto mx = max_element(f[1].begin(), f[1].end());
    cout << *mx - 1 << "\n";
    vst lst;
    for (szt v = mx - f[1].begin(); v; v = pre[0][v][0]) {
        if (szt u = pre[1][v][0]; u != v) {
            if (u < v) {
                while (v > u) lst.push_back(v--);
                while (v && a[v - 1].y == a[u].y) v--;
                while (v < u) lst.push_back(v++);
            } else if (u > v) {
                while (v < u) lst.push_back(v++);
                while (v < n && a[v + 1].y == a[u].y) v++;
                while (v > u) lst.push_back(v--);
            }
        }
        lst.push_back(v);
    }
    for (szt i = lst.size() - 1; ~i; i--) cout << a[lst[i]].id << " ";
    cout << "\n";

    szt s = N + 1, t = s + 1;
    BoundFlow g(t + 1);
    queue<pst> q;
    vb in(N), out(N);
    vector<vb> vis(2, vb(N));
    for (szt v = 0; v <= n; v++) {
        if (*mx == f[1][v]) q.push({1, v}), vis[1][v] = 1;
    }
    while (!q.empty()) {
        auto [k, v] = q.front();
        q.pop();
        for (szt u : pre[k][v]) {
            if (!vis[!k][u]) {
                q.push({!k, u});
                vis[!k][u] = 1;
            }
            if (!k) g.addEdge(u, v, 1, INF), in[u] = out[v] = 1;
        }
    }
    for (szt u = 0; u <= n; u++) {
        if (in[u]) g.addEdge(s, u, 0, N);
        if (out[u]) g.addEdge(u, t, 0, N);
    }
    return g.run(s, t, 1).second;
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
