#ifndef __SEGTREE__
#define __SEGTREE__

#include "../init.cpp"

template<typename valur_type = ll>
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
    void add(szt L, szt R, valur_type x) { add(1, 1, n, L, R, x); }
    void add(szt i, valur_type x) { add(1, 1, n, i, x); }
    void set(szt i, valur_type x) { set(1, 1, n, i, x); }
    [[nodiscard]] valur_type query(szt L, szt R) { return query(1, 1, n, L, R); }
    [[nodiscard]] valur_type query(szt i) { return query(1, 1, n, i); }
  private:
    template<typename T> void build(szt k, szt l, szt r, const vector<T> &data) {
        if (l == r) return a[k] = data[l - 1], void();
        build(Ls, data);
        build(Rs, data);
        update
    }

    void set(szt k, szt l, szt r, szt i, valur_type x) {
        if (l == r) return a[k] = x, void();
        pushdown;
        i <= mid ? set(Ls, i, x) : set(Rs, i, x);
        update
    }

    void add(szt k, szt l, szt r, szt i, valur_type x) {
        if (l == r) return a[k] += x, void();
        pushdown;
        i <= mid ? add(Ls, i, x) : add(Rs, i, x);
        update
    }

    void add(szt k, szt l, szt r, szt L, szt R, valur_type x) {
        if (l > R || L > r) return;
        if (l >= L && r <= R) return a[k] += x * (r - l + 1), b[k] += x, void();
        pushdown;
        add(Ls, L, R, x);
        add(Rs, L, R, x);
        update
    }

    [[nodiscard]] valur_type query(szt k, szt l, szt r, szt L, szt R) {
        if (l > R || L > r) return 0;
        if (l >= L && r <= R) return a[k];
        pushdown;
        return query(Ls, L, R) + query(Rs, L, R);
    }

    [[nodiscard]] valur_type query(szt k, szt l, szt r, szt i) {
        if (l == r) return a[k];
        pushdown;
        return i <= mid ? query(Ls, i) : query(Rs, i);
    }
    szt n;
    vector<valur_type> a, b;

#undef ls
#undef rs
#undef mid
#undef Ls
#undef Rs
#undef update
#undef pushdown
};

#endif
