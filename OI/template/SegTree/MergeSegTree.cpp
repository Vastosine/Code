#include "../init.cpp"

namespace Vas {
#include <cassert>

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
        szt n = 0, szt reserveSize = 0, 
        const Operation &CALCULATE = FORMER, 
        const Operation &UPDATE = MAXIMUM,
        const Operation &MERGE = MAXIMUM
    ) : n(n), CALCULATE(CALCULATE), UPDATE(UPDATE), MERGE(MERGE) {
        ls.reserve(reserveSize);
        rs.reserve(reserveSize);
        pos.reserve(reserveSize);
        data.reserve(reserveSize);
    }

    void resize(szt N) { n = N; }
    void clear(szt N) { resize(N), ls.clear(), rs.clear(), data.clear(), pos.clear(), cache.clear(); }

    szt &modify(szt &p, szt POS, ll x) { return p = modify(p, 1, n, POS, x); }
    szt &add(szt &p, szt POS, ll x) { return p = add(p, 1, n, POS, x); }
    szt modify(szt POS, ll x) { return modify(0, 1, n, POS, x); }
    szt add(szt POS, ll x) { return add(*new szt(), 1, n, POS, x); }
    ll at(szt p) const { return p ? data[p] : UPDATE.e;}
    ll operator[](szt id) const { return at(id); }

    szt merge(szt p, szt q) {
        if (!p || !q) return p | q;
        ls[p] = merge(ls[p], ls[q]);
        rs[p] = merge(rs[p], rs[q]);
        if (pos[p]) data[p] = MERGE(data[p], data[q]);
        else data[p] = UPDATE(calculate(p), calculate(q));
        cache.push_back(q);
        return p;
    }

    szt &discard(szt &p, szt L, szt R) { return p = discard(p, 1, n, L, R); }
    szt &truncateSuf(szt &p, szt L) { return p = discard(p, 1, n, L, n); }
    szt &truncatePre(szt &p, szt R) { return p = discard(p, 1, n, 1, R); }
    szt &insert(szt &p, szt x) { return modify(p, x, 1);}

    ll query(szt p, szt l, szt r) { return query(p, 1, n, l, r); }

  private:
    szt newNode() {
        if (!cache.empty()) {
            szt p = cache.back();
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

    ll query(szt p, szt l, szt r, szt L, szt R) {
        if (l > R || L > r) return UPDATE.e;
        if (l >= L && r <= R) return calculate(p);
        return UPDATE(query(Ls, L, R), query(Rs, L, R));
    }
    
    szt modify(szt p, szt l, szt r, szt POS, ll x) {
        assert(!p || p < (szt) data.size());
        if (!p) p = newNode();
        if (l == r) return data[p] = x, pos[p] = POS, p;
        POS <= mid ? ls[p] = modify(Ls, POS, x) : rs[p] = modify(Rs, POS, x);
        return update(p);
    }
    
    szt add(szt p, szt l, szt r, szt POS, ll x) {
        assert(!p || p < (szt) data.size());
        if (!p) {
            p = newNode();
            if (l == r) return data[p] = x, pos[p] = POS, p;
        }
        if (l == r) return data[p] += x, pos[p] = POS, p;
        POS <= mid ? ls[p] = add(Ls, POS, x) : rs[p] = add(Rs, POS, x);
        return update(p);
    }

    szt discard(szt p, szt l, szt r, szt L, szt R) {
        if (!p || l > R || L > r) return p;
        if (l >= L && r <= R) return discard(p), 0;
        ls[p] = discard(Ls, L, R);
        rs[p] = discard(Rs, L, R);
        return update(p);
    }

    void discard(szt p) {
        vi o(1, p);
        for (szt i = 0; i < (szt) o.size(); i++) {
            szt u = o[i];
            if (!u) continue;
            o.push_back(ls[u]);
            o.push_back(rs[u]);
            cache.push_back(u);
        }
    }

    ll update(szt p) { 
        if (!ls[p] && !rs[p]) return cache.push_back(p), 0;
        return data[p] = UPDATE(calculate(ls[p]), calculate(rs[p])), p; 
    }
    ll calculate(szt p) const { return pos[p] ? CALCULATE(pos[p], data[p]) : data[p]; }

    szt n;
    vst ls, rs, pos;
    vll data;
    const Operation CALCULATE, UPDATE, MERGE;
    vst cache;
#undef Ls
#undef Rs
#undef mid
};
}