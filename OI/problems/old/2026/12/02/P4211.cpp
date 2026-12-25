// Problem : P4211 [LNOI2014] LCA https://www.luogu.com.cn/problem/P4211
// Time    : 2026-12-02 08:38:12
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

class SegTree {
#define ls (k << 1)
#define rs (ls | 1)
#define mid ((l + r) >> 1)
#define Ls ls, l, mid
#define Rs rs, mid + 1, r
#define update a[k] = a[ls] + a[rs];
#define pushdown a[ls] += b[k] * (mid - l + 1), a[rs] += b[k] * (r - mid), b[ls] += b[k], b[rs] += b[k], b[k] = 0
  public:
    SegTree(szt n = 0) : n(n), a(n << 2), b(n << 2) {}
    template<typename T> SegTree(const vector<T> &data) : n(data.size()) {
        assign(n << 2, a, b);
        build(data);
    }

    template<typename T> void build(const vector<T> &data) { build(1, 1, n, data); }
    void add(szt L, szt R, ll x) { add(1, 1, n, L, R, x); }
    void add(szt i, ll x) { add(1, 1, n, i, x); }
    [[nodiscard]] ll query(szt L, szt R) { return query(1, 1, n, L, R); }
    [[nodiscard]] ll query(szt i) { return query(1, 1, n, i); }
  private:
    template<typename T> void build(szt k, szt l, szt r, const vector<T> &data) {
        if (l == r) return a[k] = data[l - 1], void();
        build(Ls, data);
        build(Rs, data);
        update
    }

    void add(szt k, szt l, szt r, szt L, szt R, ll x) {
        if (l > R || L > r) return;
        if (l >= L && r <= R) return a[k] += x * (r - l + 1), b[k] += x, void();
        pushdown;
        add(Ls, L, R, x);
        add(Rs, L, R, x);
        update
    }

    void add(szt k, szt l, szt r, szt i, ll x) {
        if (l == r) return a[k] += x, void();
        pushdown;
        i <= mid ? add(Ls, i, x) : add(Rs, i, x);
        update
    }

    [[nodiscard]] ll query(szt k, szt l, szt r, szt L, szt R) {
        if (l > R || L > r) return 0;
        if (l >= L && r <= R) return a[k];
        pushdown;
        return query(Ls, L, R) + query(Rs, L, R);
    }

    ll query(szt k, szt l, szt r, szt i) {
        if (l == r) return a[k];
        pushdown;
        return i <= mid ? query(Ls, i) : query(Rs, i);
    }
    szt n;
    vector<ll> a, b;

#undef ls
#undef rs
#undef mid
#undef Ls
#undef Rs
#undef update
#undef pushdown
};

class TreeDecomposition {
  public:
    TreeDecomposition(szt N = 0, szt extra = 1) : n(N + extra), e(_e), _e(n), built(0) {}
    TreeDecomposition(vector<vst> &e) : n(e.size()), e(e), _e(), built(0) {}

    void addEdge(szt u, szt v) {
        e[u].push_back(v);
        e[v].push_back(u);
        built = false;
    }

    void build(szt rt = 1) { build(vll(), rt); }

    template<typename T>
    void build(const vector<T> &a, szt rt = 1) {
        if (built) {
            if (a.empty()) {
                s = n;
            } else {
                vll data(n);
                for (szt i = 0; i < n; i++) {
                    if (~dep[i]) data[dfn[i] - 1] = a[i];
                }
                s = data;
            }
            return;
        }
        built = true;
        vst o(1, rt);
        assign(n, fa, dfn, siz, top);
        dep.assign(n, -1ull);
        son.assign(n, -1ull);
        fa[rt] = rt;
        dep[rt] = 0;
        for (szt i = 0; i < o.size(); i++) {
            szt u = o[i];
            siz[u] = 1;
            for (szt v : e[u]) {
                if (!~dep[v]) {
                    dep[v] = dep[u] + 1;
                    fa[v] = u;
                    o.push_back(v);
                }
            }
        }
        for (szt i = o.size() - 1; i; i--) {
            szt u = o[i];
            siz[fa[u]] += siz[u];
            if (!~son[fa[u]] || siz[u] > siz[son[fa[u]]]) son[fa[u]] = u;
        }

        vst st(1, rt);
        vll data;
        top[rt] = rt;
        while (!st.empty()) {
            szt u = st.back();
            st.pop_back();
            data.push_back(a.empty() || u >= a.size() ? 0 : a[u]);
            dfn[u] = data.size();
            for (szt v : e[u]) {
                if (fa[v] == u && son[u] != v) {
                    st.push_back(v);
                    top[v] = v;
                }
            }
            if (~son[u]) st.push_back(son[u]), top[son[u]] = top[u];
        }
        s = data;
    }

    szt LCA(szt u, szt v) {
        if (!built) build();
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            u = fa[top[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }

    void addPath(szt u, szt v, ll x, bool containLCA = true) {
        if (!built) build();
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            s.add(dfn[top[u]], dfn[u], x);
            u = fa[top[u]];
        }
        if (dep[u] < dep[v]) swap(u, v);
        s.add(dfn[v] + !containLCA, dfn[u], x);
    }

    ll queryPath(szt u, szt v, bool containLCA = true) {
        if (!built) build();
        ll ans = 0;
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            ans += s.query(dfn[top[u]], dfn[u]);
            u = fa[top[u]];
        }
        if (dep[u] < dep[v]) swap(u, v);
        return ans + s.query(dfn[v] + !containLCA, dfn[u]);
    }

    void addSub(szt u, ll x, bool containRoot = true) {
        if (!built) build();
        s.add(dfn[u] + !containRoot, dfn[u] + siz[u] - 1, x);
    }

    ll querySub(szt u, bool containRoot = true) {
        if (!built) build();
        return s.query(dfn[u] + !containRoot, dfn[u] + siz[u] - 1);
    }

    void addSingle(szt u, ll x) {
        if (!built) build();
        s.add(dfn[u], x);
    }

    ll querySingle(szt u) {
        if (!built) build();
        return s.query(dfn[u]);
    }

  private:
    szt n;
    vector<vst> &e, _e;
    SegTree s;
    vst fa, dep, dfn, siz, top, son;
    bool built;
};

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    TreeDecomposition g(n, 0);
    for (szt i = 1; i < n; i++) {
        szt x;
        cin >> x;
        g.addEdge(i, x);
    }
    g.build(0);
    struct Query {
        szt l, r, z, resl, resr;
        void input() {
            cin >> l >> r >> z;
        }
    };
    vector<Query> q(m);
    vector<vst> lstl(n), lstr(n);
    for (szt i = 0; i < m; i++) {
        q[i].input();
        lstr[q[i].r].push_back(i);
        if (q[i].l) lstl[q[i].l - 1].push_back(i);
        else q[i].resl = 0;
    }
    for (szt i = 0; i < n; i++) {
        g.addPath(0, i, 1);
        for (szt j : lstl[i]) {
            q[j].resl = g.queryPath(0, q[j].z);
        }
        for (szt j : lstr[i]) {
            q[j].resr = g.queryPath(0, q[j].z);
        }
    }
    for (auto &i : q) cout << (i.resr - i.resl) % 201314 << "\n";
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
