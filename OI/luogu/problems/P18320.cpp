// Problem : P18320 「ICerOI Round 2」错题 https://www.luogu.com.cn/problem/P18320
// Time    : 2026-12-21 18:48:56
#include <algorithm>
#include <iostream>
#include <map>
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
template<typename T> void Unique(T &&a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename T> void Reverse(T &&a) { reverse(a.begin(), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}

struct Interval {
    szt l;
    szt r;
    Interval(szt l = INF, szt r = 0) : l(l), r(r) {}
    Interval &operator+=(szt x) {
        Min(l, x);
        Max(r, x);
        return *this;
    }

    bool empty() const { return l > r; }

    Interval &operator+=(const Interval &it) {
        if (empty()) return *this = it;
        if (it.empty()) return *this;
        return (*this += it.l) += it.r;
    }

    Interval operator+(auto &&x) const {
        Interval y = *this;
        return y += x;
    }
};


class SegTree {
#define ls (k << 1)
#define rs (ls | 1)
#define mid ((l + r) >> 1)
#define Ls ls, l, mid
#define Rs rs, mid + 1, r
#define update a[k] = a[ls] + a[rs];
#define pushdown a[ls] += b[k], a[rs] += b[k], b[ls] += b[k], b[rs] += b[k], b[k] = {}
  public:
    SegTree(szt n = 0) : n(n), a(n << 2), b(n << 2) {}
    template<typename T> SegTree(const vector<T> &data) : n(data.size()) {
        assign(n << 2, a, b);
        build(data);
    }

    void insert(szt i, szt x) {
        add(i, i, {x, x});
        // add(i, n, {x, x});
    }

    bool check(szt i, szt x) {
        // cerr << query(1, i - 1).r << " " << query(i + 1, n).l << "\n";
        return query(1, i - 1).r <= x && x <= query(i + 1, n).l;
    }

    template<typename T> void build(const vector<T> &data) { build(1, 1, n, data); }
    void add(szt L, szt R, Interval x) { add(1, 1, n, L, R, x); }
    void add(szt i, Interval x) { add(1, 1, n, i, x); }
    void set(szt i, Interval x) { set(1, 1, n, i, x); }
    [[nodiscard]] Interval query(szt L, szt R) { return query(1, 1, n, L, R); }
    [[nodiscard]] Interval query(szt i) { return query(1, 1, n, i); }
  private:
    template<typename T> void build(szt k, szt l, szt r, const vector<T> &data) {
        if (l == r) return a[k] = data[l - 1], void();
        build(Ls, data);
        build(Rs, data);
        update
    }

    void set(szt k, szt l, szt r, szt i, Interval x) {
        if (l == r) return a[k] = x, void();
        pushdown;
        i <= mid ? set(Ls, i, x) : set(Rs, i, x);
        update
    }

    void add(szt k, szt l, szt r, szt i, Interval x) {
        if (l == r) return a[k] += x, void();
        pushdown;
        i <= mid ? add(Ls, i, x) : add(Rs, i, x);
        update
    }

    void add(szt k, szt l, szt r, szt L, szt R, Interval x) {
        if (l > R || L > r) return;
        if (l >= L && r <= R) return a[k] += x, b[k] += x, void();
        pushdown;
        add(Ls, L, R, x);
        add(Rs, L, R, x);
        update
    }

    [[nodiscard]] Interval query(szt k, szt l, szt r, szt L, szt R) {
        if (l > R || L > r) return {};
        if (l >= L && r <= R) return a[k];
        pushdown;
        return query(Ls, L, R) + query(Rs, L, R);
    }

    [[nodiscard]] Interval query(szt k, szt l, szt r, szt i) {
        if (l == r) return a[k];
        pushdown;
        return i <= mid ? query(Ls, i) : query(Rs, i);
    }

    szt n;
    vector<Interval> a, b;

#undef ls
#undef rs
#undef mid
#undef Ls
#undef Rs
#undef update
#undef pushdown
};

auto lower_bound(auto &&a, auto &&x) { return lower_bound(a.begin(), a.end(), x) - a.begin(); }

auto Main(int = 0) {
    szt n, m, q;
    cin >> n >> m >> q;
    szt s = min(n * m, n + m);
    vector<pst> a(s + 1);
    map<szt, szt> to;
    auto f = [&] (szt x) {
        x--;
        return pst{x / m + 1, x % m};
    };
    auto inp = [&] {
        vst lst;
        vector<pst> que;
        // q = 0;
        while (q--) {
            szt u, v;
            cin >> u >> v;
            lst.push_back(u);
            lst.push_back(v);
            que.push_back({u, v});
            // if (to.find(u) == to.end()) to[u] = u;
            // if (to.find(v) == to.end()) to[v] = v;
            // swap(to[u], to[v]);
        }
        Unique(lst);
        vst to(lst.size());
        for (szt i = 0; i < lst.size(); i++) to[i] = lst[i];
        for (auto &[u, v] : que) {
            swap(to[lower_bound(lst, u)], to[lower_bound(lst, v)]);
        }
        for (szt i = 1; i <= s; i++) {
            a[i] = f(i);
        }
        for (szt i = 0; i < lst.size() && lst[i] <= s; i++) {
            a[lst[i]] = f(to[i]);
        }
    };
    inp();

    auto g = [&] (szt ign = 0) {
        SegTree t(s);
        for (szt i = 1; i <= s; i++) {
            if (i == ign) continue;
            auto &[x, y] = a[i];
            if (t.check(x, y)) {
                t.insert(x, y);
            } else return i - 1;
        }
        return s;
    };

    szt x = g(), y = 0;
    if (x == s) return x + 1;
    x++;
    for (szt i = 1; i < x; i++) {
        if ((a[x].first > a[i].first && a[x].second < a[i].second) || (a[x].first < a[i].first && a[x].second > a[i].second)) y = i;
    }
    return max(g(x), g(y));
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
