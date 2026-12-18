#ifndef VAS_RAND
#define VAS_RAND

#include "../init.cpp"
#include <random>
#include <vector>
#include <set>

mt19937_64 rng;
ll rnd(ll l, ll r) { return rng() % (r - l + 1) + l; }
template<typename A, typename B> 
ll rndp(pair<A, B> range) { return rnd(range.first, range.second); }
string rndString(szt n, char l = 'a', char r = 'z') {
    string s(n, 0);
    for (auto &i : s) i = rnd(l, r);
    return s;
}

vector<string> rndstrings(szt n, pst len, bool distinct = false, char l = 'a', char r = 'z') {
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
vector<ll> rndArray(szt &n, ll l, ll r, F &&f) {
    vector<ll> a(n);
    return rndArray(a, l, r, f);
}
vector<ll> rndArray(szt &n, ll l, ll r) { return rndArray(n, l, r, rnd); }

class genTree {
  public:
    genTree(szt n, szt l = 1, szt r = 1) : n(n), l(l), r(r), fa(n, -1), e(n) {}

    void build() {
        szt roll = rnd(0, 9);
        if (roll == 0) {
            for (szt i = 1; i < n; i++) {
                addEdge(i - 1, i);
            }
        } else if (roll == 1) {
            for (szt i = 1; i < n; i++) {
                addEdge(0, i);
            }
        }
        for (szt i = 1; i < n; i++) {
            szt u = rnd(0, n - 1), v = rnd(0, n - 1);
        }
    }

  private:
    bool addEdge(szt u, szt v) {
        if (getFa(u) == getFa(v)) return false;
        szt w = rnd(l, r);
        e[u].push_back({v, w});
        e[v].push_back({u, w});
        return true;
    }

    szt getFa(szt u) {
        return fa[u] = ~fa[u] ? u : fa[u] == u ? u : getFa(fa[u]);
    }

    szt merge(szt u, szt v) {
        return fa[getFa(v)] = getFa(u);
    }

    szt n, l, r;
    vst fa;
    vector<vector<pst>> e;
};

#endif