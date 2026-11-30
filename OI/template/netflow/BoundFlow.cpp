#ifndef __BOUND_FLOW__
#define __BOUND_FLOW__

#include "HLPP.cpp"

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

#endif
