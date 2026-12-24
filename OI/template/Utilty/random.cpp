#ifndef VAS_RAND
#define VAS_RAND

#include "../init.cpp"
#include <random>
#include <vector>
#include <set>
#include <tuple>

mt19937_64 rng;
double rndd() { return rng() / (double)(szt)-1; }
ll rnd(ll l, ll r) { return rng() % (r - l + 1) + l; }
template<typename A, typename B> 
ll rndp(pair<A, B> range) { return rnd(range.first, range.second); }
string rndString(szt n, char l = 'a', char r = 'z') {
    string s(n, 0);
    for (auto &i : s) i = rnd(l, r);
    return s;
}

vector<string> rndStrings(szt n, pst len, bool distinct = false, char l = 'a', char r = 'z') {
    if (distinct) {
        set<string> ans;
        while (ans.size() < n) ans.insert(rndString(rndp(len), l, r));
        return vector<string>(ans.begin(), ans.end());
    }
    vector<string> ans;
    while (ans.size() < n) ans.push_back(rndString(rndp(len), l, r));
    return ans;
}

template<typename T, typename F>
T &&rndArray(T &&a, ll l, ll r, F &&f) {
    for (auto &&i : a) i = f(l, r);
    return a;
}
template<typename T, typename V>
T &&rndArray(T &&a, ll l, ll r) { return rndArray(a, l, r, rng); }

template<typename F>
vector<ll> rndArray(szt n, ll l, ll r, F &&f) {
    vector<ll> a(n);
    return rndArray(a, l, r, f);
}
vector<ll> rndArray(szt n, ll l, ll r) { return rndArray(n, l, r, rnd); }

class GenTree {
  public:
    GenTree(szt n, ll l = 1, ll r = 1, bool toBuild = true) : n(n), l(l), r(r), fa(n), sz(n, 1), e(n) {
        for (szt i = 0; i < n; i++) fa[i] = i;
        if (toBuild) build();
    }

    // 混合多种形状：链 / 星 / 随机父亲 / 偏深 / Prüfer 均匀 / 毛毛虫
    void build() {
        for (szt i = 0; i < n; i++) fa[i] = i, sz[i] = 1, e[i].clear();
        if (n <= 1) return;
        switch (rnd(0, 5)) {
        case 0: buildChain(); break;
        case 1: buildStar(); break;
        case 2: buildRandomParent(); break;
        case 3: buildDeep(); break;
        case 4: buildPrufer(); break;
        default: buildCaterpillar(); break;
        }
    }

    const vector<vector<pair<szt, ll>>> &adj() const { return e; }
    const szt &size() const { return n; }

    // 返回 n-1 条无向边，每条只出现一次，格式为 (u, v, w)
    vector<tuple<szt, szt, ll>> edges(szt index = 1) const {
        vector<tuple<szt, szt, ll>> res;
        if (n > 0) res.reserve(n - 1);
        for (szt u = 0; u < n; u++)
            for (auto [v, w] : e[u])
                if (u < v) res.push_back({u + index, v + index, w});
        return res;
    }

    // 输出 n-1 条边，节点编号从 1 开始；withWeight 为 true 时同时输出边权
    void print(bool withWeight = false, szt index = 1) const {
        for (auto [u, v, w] : edges(index)) {
            cout << u << " " << v;
            if (withWeight) cout << " " << w;
            cout << "\n";
        }
    }

  private:
    bool addEdge(szt u, szt v) {
        szt ru = getFa(u), rv = getFa(v);
        if (ru == rv) return false;
        if (sz[ru] < sz[rv]) swap(ru, rv);
        fa[rv] = ru;
        sz[ru] += sz[rv];
        ll w = rnd(l, r);
        e[u].push_back({v, w});
        e[v].push_back({u, w});
        return true;
    }

    szt getFa(szt u) {
        return fa[u] == u ? u : fa[u] = getFa(fa[u]);
    }

    vector<szt> shuffledNodes() const {
        vector<szt> p(n);
        for (szt i = 0; i < n; i++) p[i] = i;
        shuffle(p.begin(), p.end(), rng);
        return p;
    }

    void buildChain() {
        auto p = shuffledNodes();
        for (szt i = 1; i < n; i++) addEdge(p[i - 1], p[i]);
    }

    void buildStar() {
        szt c = (szt)rnd(0, (ll)n - 1);
        for (szt i = 0; i < n; i++)
            if (i != c) addEdge(c, i);
    }

    void buildRandomParent() {
        for (szt i = 1; i < n; i++) addEdge((szt)rnd(0, (ll)i - 1), i);
    }

    void buildDeep() {
        for (szt i = 1; i < n; i++) {
            if (rnd(0, 99) < 70) addEdge(i - 1, i);
            else addEdge((szt)rnd(0, (ll)i - 1), i);
        }
    }

    void buildPrufer() {
        if (n == 2) {
            addEdge(0, 1);
            return;
        }
        vector<szt> seq(n - 2), deg(n, 1);
        for (auto &x : seq) {
            x = (szt)rnd(0, (ll)n - 1);
            deg[x]++;
        }
        set<szt> leaves;
        for (szt i = 0; i < n; i++)
            if (deg[i] == 1) leaves.insert(i);
        for (szt x : seq) {
            szt leaf = *leaves.begin();
            leaves.erase(leaves.begin());
            addEdge(leaf, x);
            if (--deg[x] == 1) leaves.insert(x);
        }
        auto it = leaves.begin();
        szt u = *it++;
        addEdge(u, *it);
    }

    void buildCaterpillar() {
        auto p = shuffledNodes();
        szt k = (szt)rnd(1, (ll)n);
        for (szt i = 1; i < k; i++) addEdge(p[i - 1], p[i]);
        for (szt i = k; i < n; i++)
            addEdge(p[(szt)rnd(0, (ll)k - 1)], p[i]);
    }

    szt n;
    ll l, r;
    vst fa, sz;
    vector<vector<pair<szt, ll>>> e;
};

#endif