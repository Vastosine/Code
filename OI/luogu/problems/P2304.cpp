// Problem : P2304 [NOI2015] 小园丁与老司机 https://www.luogu.com.cn/problem/P2304
// Time    : 2026-11-30 16:29:32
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
template<typename T> void Unique(vector<T> &a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}

auto Main(int = 0) {
    szt n;
    cin >> n;
    szt N = n + 1;
    struct Point {
        ll x, y;
        szt id;
        ll LU() { return x + y; }
        ll RU() { return x - y; }
        bool operator<(const Point &p) const { return pll{y, x} < pll{p.y, p.x}; }
    };
    vector<Point> a(N);
    for (szt i = 1; i <= n; i++) cin >> a[i].x >> a[i].y, a[i].id = i;
    Sort(a);
    map<ll, vst> lu, ru, up;
    for (szt i = 0; i <= n; i++) {
        lu[a[i].LU()].push_back(i);
        ru[a[i].RU()].push_back(i);
        up[a[i].x].push_back(i);
    }
    for (auto &[u, v] : lu) Sort(v);
    for (auto &[u, v] : ru) Sort(v);
    for (auto &[u, v] : up) Sort(v);
    vector<vst> e(N);
    for (szt i = 0; i <= n; i++) {
        auto f = [&] (const vst &p) {
            auto it = upper_bound(p.begin(), p.end(), i, [&] (auto u, auto v) {
                return a[u].y < a[v].y;
            });
            if (it != p.end()) e[i].push_back(*it);
        };
        f(up[a[i].x]);
        f(lu[a[i].LU()]);
        f(ru[a[i].RU()]);
    }
    vector<vst> f(2, vst(N));
    vector<vector<vst>> pre(2, vector<vst>(N));
    f[0][0] = 1;
    // vst premax(N), sufmax(N);
    for (szt l = 0, r = 0; l <= n; l = ++r) {
        while (r < n && a[r + 1].y == a[r].y) r++;
        // for (szt j = l; j <= r; j++) premax[j] = sufmax[j] = f[0][j];
        // for (szt j = l + 1; j <= r; j++) premax
        for (szt u = l; u <= r; u++) {
            szt pm = u == l ? 0 : *max_element(f[0].begin() + l, f[0].begin() + u);
            szt sm = u == r ? 0 : *max_element(f[0].begin() + u + 1, f[0].begin() + r + 1);
            f[1][u] = max({f[0][u], pm + u - l, sm + r - u});
            if (f[0][u] == f[1][u]) pre[1][u].push_back(u);
            if (pm + u - l == f[1][u]) for (szt j = l; j < u; j++) {
                if (f[0][j] == pm) pre[1][u].push_back(j);
            }
            if (sm + r - u == f[1][u]) for (szt j = u + 1; j <= r; j++) {
                if (f[0][j] == sm) pre[1][u].push_back(j);
            }
            
            if (!f[1][u]) continue;

            for (szt v : e[u]) {
                if (f[1][u] + 1 > f[0][v]) {
                    f[0][v] = f[1][u] + 1;
                    pre[0][v].clear();
                }
                if (f[1][u] + 1 == f[0][v]) {
                    pre[0][v].push_back(u);
                }
            }
        }
    }
    auto mx = max_element(f[1].begin(), f[1].end());
    cout << *mx - 1 << "\n";
    vst lst;
    for (szt v = mx - f[1].begin(); v; v = pre[0][v][0]) {
        if (szt u = pre[1][v][0]; u != v) {
            if (u < v) {
                while (v > u) lst.push_back(v--);
                while (a[v - 1].y == a[u].y) v--;
                while (v < u) lst.push_back(v++);
            } else if (u > v) {
                while (v < u) lst.push_back(v++);
                while (a[v + 1].y == a[u].y) v++;
                while (v > u) lst.push_back(v--);
            }
        }
        lst.push_back(v);
    }
    for (szt i = lst.size() - 1; ~i; i--) cout << a[lst[i]].id << " ";
    return 0;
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
