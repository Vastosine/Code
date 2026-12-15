// Problem : P5537 【XR-3】系统设计 https://www.luogu.com.cn/problem/P5537
// Time    : 2026-12-14 16:44:48
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std; typedef long long ll; typedef vector<bool> vb; typedef vector<int> vi; typedef vector<ll> vll; typedef pair<int, int> pii; typedef pair<ll, ll> pll;
typedef unsigned int szt; typedef vector<szt> vst; typedef pair<szt, szt> pst;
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

const szt M = 1e6 + 3, N = 5e5 + 1;
vst B;
void init() {
    B.assign(N + 1, 1);
    for (szt i = 1; i <= N; i++) {
        B[i] = B[i - 1] * M;
    }
}

struct BitTree {
    static szt lowbit(szt x) { return x & -x; }

    BitTree(const vst &data) {
        build(data);
    }

    void build(const vst &data) {
        szt n = data.size();
        a.assign(n + 1, 0);
        for (szt i = 1; i <= n; i++) {
            for (szt j = i; j <= n; j += lowbit(j)) {
                a[j] += B[j - i] * data[i - 1];
            }
        }
    }

    void set(szt i, szt x) {
        add(i, x - query(i, i));
    }

    void add(szt i, szt x) {
        for (szt j = i; j < a.size(); j += lowbit(j)) {
            a[j] += B[j - i] * x;
        }
    }

    szt query(szt r) {
        szt res = 0;
        for (szt j = r; j; j -= lowbit(j)) {
            res += a[j] * B[r - j];
        }
        return res;
    }

    szt query(szt l, szt r) { return query(r) - query(l - 1) * B[r - l + 1]; }

    vst a;
};

auto Main(int = 0) {
    szt n, m, q;
    cin >> n >> m >> q;
    vst fa(n + 1), data(m);
    vector<vst> e(n + 1);
    for (szt i = 1; i <= n; i++) cin >> fa[i], e[fa[i]].push_back(i);
    cin >> data;
    BitTree t(data);

    szt rt = min_element(fa.begin() + 1, fa.end()) - fa.begin();

    vst o(1, rt), dep(n + 1);
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        Sort(e[u]);
        for (szt v : e[u]) {
            o.push_back(v);
            dep[v] = dep[u] + 1;
        }
    }

    vector<pst> g;
    g.reserve(1e7);

    const szt D = __lg(*max_element(dep.begin(), dep.end())) + 1;
    vector<pst> f((n + 1) * (D + 1));
    auto F = [&] (szt i, szt j) {
        return i * (D + 1) + j;
    };
    // vector<vector<vector<pst>>> f(n + 1, vector<vector<pst>>(D + 1));
    for (szt u : o) {
        f[F(u, 0)] = {g.size(), 0};
        for (szt i = 0; i < e[u].size(); i++) {
            szt v = e[u][i];
            g.push_back({i + 1, v});
            f[F(u, 0)].second++;
        }
    }
    for (szt d = 0; d < D; d++) {
        for (szt u : o) {
            auto &[P, Q] = f[F(u, d + 1)] = {g.size(), 0};
            for (szt i = 0; i < f[F(u, d)].second; i++) {
            // for (auto &[x, v] : f[F(u, d)]) {
                auto &[x, v] = g[i + f[F(u, d)].first];
                for (szt j = 0; j < f[F(v, d)].second; j++) {
                // for (auto &[y, w] : f[F(v, d)]) {
                    auto &[y, w] = g[j + f[F(v, d)].first];
                    g.push_back({x * B[1 << d] + y, w});
                    Q++;
                }
            }
            sort(g.begin() + P, g.begin() + P + Q);
        }
    }

    auto find = [&] (const pst &p, szt x) -> szt {
        auto &[l, T] = p;
        auto it = lower_bound(g.begin() + l, g.begin() + l + T, pst{x, 0});
        if (it != g.begin() + l + T && it->first == x) return it->second;
        return 0;
    };
    // cerr << t.query(3) << "\n";

    while (q--) {
        szt op, u, l, r;
        cin >> op;
        if (op == 2) {
            cin >> l >> u;
            t.set(l, u);
        } else {
            cin >> u >> l >> r;
            // cerr << u << l << r <<"\n";
            for (szt d = D; ~d; d--) if (szt to = l + (1 << d) - 1; to <= r) {
                szt y = t.query(l, to);
                if (szt v = find(f[F(u, d)], y)) {
                    u = v;
                    l = to + 1;
                } 
            }
            cout << u << "\n";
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
