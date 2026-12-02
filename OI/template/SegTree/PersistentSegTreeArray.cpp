#include "../init.cpp"

namespace Vas {
struct Operation { 
    inline ll operator()(ll x, ll y) const { return f(x, y); }
    inline ll operator*() const { return e; } 
    ll (*f)(ll, ll);
    ll e;
    template<typename F> Operation(F &&f, ll e = 0) : f(f), e(e) {}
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
#define This p, l, r
  public:
    SegTree(
        szt n, szt reserveSize = 0, 
        const Operation &CALCULATE = LATTER, 
        const Operation &UPDATE = ADD
    ) : n(n), ls(1), rs(1), data(1), CALCULATE(CALCULATE), UPDATE(UPDATE) { reserve(reserveSize); }

    void reserve(szt reserveSize) {
        ls.reserve(reserveSize);
        rs.reserve(reserveSize);
        data.reserve(reserveSize);
    }

    template<typename T>
    szt &build(szt &p, const vector<T> &input, szt pos = 1) { return p = build(p, 1, n, input, pos); }

    [[nodiscard]] szt modify(szt p, szt pos, ll x) { return modify(p, 1, n, pos, x); }

    [[nodiscard]] ll query(szt p, szt pos) const { return query(p, 1, n, pos); }
  private:
    template<typename T>
    [[nodiscard]] szt build(szt p, szt l, szt r, const vector<T> &input, szt pos = 1) {
        if (!p) p = newNode();
        if (l == r) return data[p] = input[l - pos], p;
        ls[p] = build(Ls, input, pos);
        rs[p] = build(Rs, input, pos);
        return update(This);
    }

    [[nodiscard]] szt modify(szt pre, szt l, szt r, szt pos, ll x) {
        szt p = newNode();
        if (l == r) return data[p] = x, p;
        ls[p] = ls[pre], rs[p] = rs[pre];
        pos <= mid ? ls[p] = modify(Ls, pos, x) : rs[p] = modify(Rs, pos, x);
        return update(This);
    } 

    [[nodiscard]] ll query(szt p, szt l, szt r, szt pos) const {
        if (!p) return *UPDATE;
        if (l == r) return data[p];
        return pos <= mid ? query(Ls, pos) : query(Rs, pos);
    }

    szt update(szt p, szt l, szt r) {
        if (l < r) data[p] = UPDATE(calculate(Ls), calculate(Rs));
        return p;
    }

    ll calculate(szt p, szt l, szt r) const { return l == r ? CALCULATE(l, data[p]) : data[p]; }

    szt newNode() { return ls.push_back(0), rs.push_back(0), data.push_back(*UPDATE), data.size() - 1; }

    szt n;
    vi ls, rs;
    vll data;
    const Operation &CALCULATE, &UPDATE;
};

}
