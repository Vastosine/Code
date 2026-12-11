// Problem : P1273 [CHCI 2002 Final Exam #2] 有线电视网 https://www.luogu.com.cn/problem/P1273
// Time    : 2026-12-10 18:34:40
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

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vector<vector<pst>> e;
    vst val, siz, fa;
    vector<vll> f;
    assign(n + 1, e, val, siz, fa, f);
    for (szt i = 1; i <= n - m; i++) {
        szt k;
        cin >> k;
        e[i].assign(k, {});
        cin >> e[i];
    }
    for (szt i = n - m + 1; i <= n; i++) cin >> val[i];
    vst o(1, 1);
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        for (auto &[v, w] : e[u]) {
            o.push_back(v);
            fa[v] = u;
        }
    }
    for (szt i = o.size() - 1; ~i; i--) {
        szt u = o[i];
        siz[u] += e[u].empty();
        siz[fa[u]] += siz[u];
        f[u].assign(siz[u] + 1, -INF);
        f[u][0] = 0;
        if (e[u].empty()) f[u][1] = (ll) val[u];
        else for (auto &[v, w] : e[u]) {
            for (szt j = siz[u]; ~j; j--) {
                for (szt k = 0; k <= siz[v] && k <= j; k++) {
                    Max(f[u][j], f[u][j - k] + (k > 0) * (f[v][k] - (ll) w));
                }
            }
        }
    }
    szt ans = 0;
    for (szt i = 1; i <= m; i++) {
        if (f[1][i] >= 0) ans = i;
    }
    return ans;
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
