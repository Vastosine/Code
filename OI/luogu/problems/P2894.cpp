// Problem : P2894 [USACO08FEB] Hotel G https://www.luogu.com.cn/problem/P2894
// Time    : 2026-12-01 14:23:34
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

struct SegTree {
#define ls (k << 1)
#define rs (ls | 1)
#define mid ((l + r) >> 1)
#define Ls ls, l, mid
#define Rs rs, mid + 1, r
    szt n;
    vst a, op, lx[2], rx[2], mx[2];
    SegTree(const vst &data) : n(data.size()) {
        assign(n << 2, a, op, lx[0], lx[1], rx[0], rx[1], mx[0], mx[1]);
        build(1, 1, n, data);
    }

    void build(szt k, szt l, szt r, const vst &data) {
        if (l == r) return apply(k, l, r, data[l - 1]), void();
        build(Ls, data);
        build(Rs, data);
        update(k, l, r);
    }

    vst apply(szt k, szt l, szt r, szt o) {
        szt num = r - l + 1;
        if (o == 2) {
            if (!op[k] || op[k] == 3) {
                a[k] = r - l + 1 - a[k];
                swap(lx[0][k], lx[1][k]);
                swap(rx[0][k], rx[1][k]);
                swap(mx[0][k], mx[1][k]);
                op[k] = 3 - op[k];
                return {0, 0, 0};
            } else o = !(op[k] - 1);
        }
        if (o < 2) {
            a[k] = mx[1][k] = lx[1][k] = rx[1][k] = o * num;
            mx[0][k] = lx[0][k] = rx[0][k] = !o * num;
        }
        if (o < 3) op[k] = o + 1;
        if (o == 3) return {a[k]};
        if (o == 4) return {mx[1][k], lx[1][k], rx[1][k]};
        return {0, 0, 0};
    }

    void update(szt k, szt l, szt r) {
        a[k] = a[ls] + a[rs];
        op[k] = 0;
        for (szt K = 0; K <= 1; K++) {
            mx[K][k] = max({mx[K][ls], mx[K][rs], rx[K][ls] + lx[K][rs]});
            lx[K][k] = lx[K][ls] + (lx[K][ls] == mid - l + 1 ? lx[K][rs] : 0);
            rx[K][k] = rx[K][rs] + (rx[K][rs] == r - mid ? rx[K][ls] : 0);
        }
    }

    void pushdown(szt k, szt l, szt r) {
        if (op[k]) {
            apply(Ls, op[k] - 1);
            apply(Rs, op[k] - 1);
        }
        op[k] = 0;
    }

    vst operation(szt k, szt l, szt r, szt o, szt L, szt R) {
        if (l > R || L > r) return {0, 0, 0};
        if (l >= L && r <= R) return apply(k, l, r, o);
        pushdown(k, l, r);
        if (o == 3) return {operation(Ls, o, L, R)[0] + operation(Rs, o, L, R)[0], 0, 0};
        if (o == 4) {
            vst p = operation(Ls, o, L, R), q = operation(Rs, o, L, R);
            return {
                max({p[0], q[0], p[2] + q[1]}),
                p[1] + (L <= mid && mid - max(L, l) + 1 == p[1] ? q[1] : 0),
                q[2] + (R > mid && min(r, R) - mid == q[2] ? p[2] : 0)
            };
        }
        operation(Ls, o, L, R);
        operation(Rs, o, L, R);
        update(k, l, r);
        return {0, 0, 0};
    }

    szt query(szt r) { return operation(1, 1, n, 4, 1, r)[0]; }
};

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    SegTree s(vst(n, 1));
    while (m--) {
        szt op, x, y;
        cin >> op >> x;
        if (op == 1) {
            if (s.query(n) < x) {
                cout << "0\n";
            } else {
                szt l = 0, r = n;
                while (l < r - 1) {
                    szt t = (l + r) >> 1;
                    if (s.query(t) >= x) r = t;
                    else l = t;
                }
                szt L = r - x + 1;
                cout << L << "\n";
                s.operation(1, 1, n, 0, L, r);
            }
        } else {
            cin >> y;
            s.operation(1, 1, n, 1, x, x + y - 1);
        }
    }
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
