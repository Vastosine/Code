// Problem : P4556 【模板】线段树合并 / [Vani 有约会] 雨天的尾巴 https://www.luogu.com.cn/problem/P4556
// Time    : 2026-12-02 09:27:01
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

namespace Vas {
#include <cassert>

using ll = long long;
const ll INF = 1ll << 60;
using vll = vector<ll>;
using vi = vector<int>;
using pii = pair<int, int>;

struct Operation { 
    inline ll operator()(ll x, ll y) const { return f(x, y); }
    inline ll operator*() const { return e; } 
    ll (*f)(ll, ll);
    ll e;
    template<typename F> Operation(F f, ll e = 0) : f(f), e(e) {}
};
static const Operation ADD = Operation([] (ll x, ll y) { return x + y; });
static const Operation MULTIPLE = Operation([] (ll x, ll y) { return x * y; }, 1);
static const Operation MINIMUM = Operation([] (ll x, ll y) { return min(x, y); }, INF);
static const Operation MAXIMUM = Operation([] (ll x, ll y) { return max(x, y); }, -INF);
static const Operation FORMER = Operation([] (ll x, ll) { return x; });
static const Operation LATTER = Operation([] (ll, ll y) { return y; });

class SegTree {
#define mid ((l + r) >> 1)
#define Ls ls[p], l, mid
#define Rs rs[p], mid + 1, r
  public:

    SegTree(
        int n = 0, int reserveSize = 0, 
        const Operation &CALCULATE = FORMER, 
        const Operation &UPDATE = MAXIMUM,
        const Operation &MERGE = MAXIMUM
    ) : n(n), CALCULATE(CALCULATE), UPDATE(UPDATE), MERGE(MERGE) {
        ls.reserve(reserveSize);
        rs.reserve(reserveSize);
        pos.reserve(reserveSize);
        data.reserve(reserveSize);
    }

    void resize(int N) { n = N; }
    void clear(int N) { resize(N), ls.clear(), rs.clear(), data.clear(), pos.clear(), cache.clear(); }

    int &modify(int &p, int POS, ll x) { return p = modify(p, 1, n, POS, x); }
    int &add(int &p, int POS, ll x) { return p = add(p, 1, n, POS, x); }
    int modify(int POS, ll x) { return modify(0, 1, n, POS, x); }
    int add(int POS, ll x) { return add(*new int(), 1, n, POS, x); }
    ll at(int p) const { return p ? data[p] : UPDATE.e;}
    ll operator[](int id) const { return at(id); }

    int merge(int p, int q) {
        if (!p || !q) return p | q;
        ls[p] = merge(ls[p], ls[q]);
        rs[p] = merge(rs[p], rs[q]);
        if (pos[p]) data[p] = MERGE(data[p], data[q]);
        else data[p] = UPDATE(calculate(ls[p]), calculate(rs[p]));
        cache.push_back(q);
        return p;
    }

    int &discard(int &p, int L, int R) { return p = discard(p, 1, n, L, R); }
    int &truncateSuf(int &p, int L) { return p = discard(p, 1, n, L, n); }
    int &truncatePre(int &p, int R) { return p = discard(p, 1, n, 1, R); }
    int &insert(int &p, int x) { return modify(p, x, 1);}

    int query(int p) { return data[p] ? query(p, 1, n, data[p]) : 0; }

    int query(int p, int l, int r, int x) {
        if (l == r) return x == data[p] ? l : 0;
        int res = 0;
        if (data[ls[p]] == x) res = query(Ls, x);
        if (!res && data[rs[p]] == x) res = query(Rs, x);
        return res;
    }

    int newNode() {
        if (!cache.empty()) {
            int p = cache.back();
            cache.pop_back();
            ls[p] = rs[p] = pos[p] = 0;
            data[p] = UPDATE.e;
            return p;
        }
        ls.push_back(0), rs.push_back(0), data.push_back(UPDATE.e);
        pos.push_back(0);
        if (data.size() <= 1) newNode();
        return data.size() - 1;
    }
    
    int modify(int p, int l, int r, int POS, ll x) {
        assert(!p || p < (int) data.size());
        if (!p) p = newNode();
        if (l == r) return data[p] = x, pos[p] = POS, p;
        POS <= mid ? ls[p] = modify(Ls, POS, x) : rs[p] = modify(Rs, POS, x);
        return update(p);
    }
    
    int add(int p, int l, int r, int POS, ll x) {
        assert(!p || p < (int) data.size());
        if (!p) {
            p = newNode();
            if (l == r) return data[p] = x, pos[p] = POS, p;
        }
        if (l == r) return data[p] += x, pos[p] = POS, p;
        POS <= mid ? ls[p] = add(Ls, POS, x) : rs[p] = add(Rs, POS, x);
        return update(p);
    }

    int discard(int p, int l, int r, int L, int R) {
        if (!p || l > R || L > r) return p;
        if (l >= L && r <= R) return discard(p), 0;
        ls[p] = discard(Ls, L, R);
        rs[p] = discard(Rs, L, R);
        return update(p);
    }

    void discard(int p) {
        vi o(1, p);
        for (int i = 0; i < (int) o.size(); i++) {
            int u = o[i];
            if (!u) continue;
            o.push_back(ls[u]);
            o.push_back(rs[u]);
            cache.push_back(u);
        }
    }

    ll update(int p) { 
        if (!ls[p] && !rs[p]) return cache.push_back(p), 0;
        return data[p] = UPDATE(calculate(ls[p]), calculate(rs[p])), p; 
    }
    ll calculate(int p) const { return pos[p] ? CALCULATE(pos[p], data[p]) : data[p]; }

    int n;
    vi ls, rs, pos;
    vll data;
    const Operation CALCULATE, UPDATE, MERGE;
    vi cache;
#undef Ls
#undef Rs
#undef mid
};


}
vector<vi> e, f;
int n;
vi dep, o;
int D;

void initLCA(int root = 1) {
    D = __lg(n) + 1;
    f.assign(n + 1, vi(D + 1));
    dep.assign(n + 1, 0);
    o.assign(1, root);
    dep[root] = 1;
    f[root][0] = root;
    for (int i = 0; i < (int) o.size(); i++) {
        int u = o[i];
        for (int v : e[u]) {
            if (!dep[v]) dep[v] = dep[u] + 1, o.push_back(v), f[v][0] = u;
        }
    }
    for (int d = 0; d < D; d++) {
        for (int u = 1; u <= n; u++) {
            f[u][d + 1] = f[f[u][d]][d];
        }
    }
}

int LCA(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int d = D; ~d; d--) {
        int nu = f[u][d];
        if (dep[nu] >= dep[v]) u = nu;
    }
    if (u == v) return u;
    for (int d = D; ~d; d--) {
        int nu = f[u][d], nv = f[v][d];
        if (nu != nv) u = nu, v = nv;
    }
    return f[u][0];
}

auto Main(int = 0) {
    szt m;
    cin >> n >> m;
    assign(n + 1, e);
    for (szt i = 1; i < n; i++) {
        szt u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    vi rt(n + 1);
    initLCA();
    Vas::SegTree s(1e5 + 1, 2e6, Vas::LATTER, Vas::MAXIMUM, Vas::ADD);
    while (m--) {
        szt u, v, w;
        cin >> u >> v >> w;
        szt x = LCA(u, v);
        s.add(rt[u], w, 1);
        s.add(rt[v], w, 1);
        s.add(rt[x], w, -1);
        if (x != 1) s.add(rt[f[x][0]], w, -1);
    }
    vst ans(n + 1);
    for (szt i = o.size() - 1; ~i; i--) {
        szt u = o[i];
        ans[u] = s.query(rt[u]);
        // cout << s[s.ls[rt[u]]] << " " << s[s.rs[rt[u]]] << "\n";
        if (u != 1) rt[f[u][0]] = s.merge(rt[f[u][0]], rt[u]);
    }
    for (szt u = 1; u <= n; u++) cout << ans[u] << "\n";
    return 0;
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
