// Problem : P4194 矩阵 https://www.luogu.com.cn/problem/P4194
// Time    : 2026-11-30 13:53:33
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
    szt n, m;
    cin >> n >> m;
    vector<vll> a(n, vll(m));
    cin >> a;
    ll L, R;
    cin >> L >> R;
    ll lim = R - L;
    vll sx(n), sy(m);
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < m; j++) {
            sx[i] += a[i][j] - L;
            sy[j] += a[i][j] - L;
        }
    }
    szt s = n + m, t = s + 1, N = t + 1;
    auto check = [&] (ll x) {
        BoundFlow g(N);
        vst e(n + m);
        for (szt i = 0; i < n; i++) {
            if (sx[i] < -x) return false;
            e[i] = g.addEdge(s, i, sx[i] - x, sx[i] + x);
        }
        for (szt i = 0; i < m; i++) {
            if (sy[i] < -x) return false;
            e[i + n] = g.addEdge(i + n, t, sy[i] - x, sy[i] + x);
        }
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < m; j++) {
                g.addEdge(i, j + n, 0, lim);
            }
        }
        return g.feasible(s, t).first;
    };
    ll l = -1, r = 1e6;
    while (l < r - 1) {
        ll x = (l + r) >> 1;
        if (check(x)) r = x;
        else l = x;
    }
    return r;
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
