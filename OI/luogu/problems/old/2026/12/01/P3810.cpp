// Problem : P3810 【模板】三维偏序 / 陌上花开 https://www.luogu.com.cn/problem/P3810
// Time    : 2026-12-01 18:52:40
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
    void set(szt i, ll x) { set(1, 1, n, i, x); }
    [[nodiscard]] ll query(szt L, szt R) { return query(1, 1, n, L, R); }
    [[nodiscard]] ll query(szt i) { return query(1, 1, n, i); }
  private:
    template<typename T> void build(szt k, szt l, szt r, const vector<T> &data) {
        if (l == r) return a[k] = data[l - 1], void();
        build(Ls, data);
        build(Rs, data);
        update
    }

    void set(szt k, szt l, szt r, szt i, ll x) {
        if (l == r) return a[k] = x, void();
        pushdown;
        i <= mid ? set(Ls, i, x) : set(Rs, i, x);
        update
    }

    void add(szt k, szt l, szt r, szt i, ll x) {
        if (l == r) return a[k] += x, void();
        pushdown;
        i <= mid ? add(Ls, i, x) : add(Rs, i, x);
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

    [[nodiscard]] ll query(szt k, szt l, szt r, szt L, szt R) {
        if (l > R || L > r) return 0;
        if (l >= L && r <= R) return a[k];
        pushdown;
        return query(Ls, L, R) + query(Rs, L, R);
    }

    [[nodiscard]] ll query(szt k, szt l, szt r, szt i) {
        if (l == r) return a[k];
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

bool cmp(const vst &p, const vst &q) {
    return p[1] < q[1];
} 

bool eq(const vst &p, const vst &q) {
    return p[0] == q[0] && p[1] == q[1] && p[2] == q[2];
} 

auto Main(int = 0) {
    szt n, d;
    cin >> n >> d;
    vector<vst> a(n, vst(4));
    for (szt i = 0; i < n; i++) cin >> a[i][0] >> a[i][1] >> a[i][2], a[i][3] = i;
    cin >> a;
    vst lst;
    for (auto &i : a) lst.push_back(i[2]);
    Unique(lst);
    for (auto &i : a) {
        i[2] = lower_bound(lst.begin(), lst.end(), i[2]) - lst.begin() + 1;
    }
    Sort(a);
    vst f(n);
    SegTree s(n);
    auto solve = [&] (auto &&F, szt l, szt r) {
        if (l == r) return;
        szt mid = (l + r) >> 1;
        F(F, l, mid);
        F(F, mid + 1, r);
        sort(a.begin() + l, a.begin() + mid + 1, cmp);
        sort(a.begin() + mid + 1, a.begin() + r + 1, cmp);
        for (szt i = mid + 1, cur = l; i <= r; i++) {
            while (cur <= mid && a[cur][1] <= a[i][1]) s.add(a[cur++][2], 1);
            f[a[i][3]] += s.query(0, a[i][2]);
        }
        for (szt i = l; i <= mid; i++) s.set(a[i][2], 0);
    };
    solve(solve, 0, n - 1);
    vst ans(n);
    Sort(a);
    for (szt i = n - 1; i; i--) {
        if (eq(a[i - 1], a[i])) f[a[i - 1][3]] = f[a[i][3]];
    }
    for (auto i : f) ans[i]++;
    for (auto i : ans) cout << i << "\n";
    return ans;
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
