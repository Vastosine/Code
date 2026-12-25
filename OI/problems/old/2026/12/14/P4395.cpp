// Problem : P4395 [BalticOI 2003] Gem 气垫车 (Day 1) https://www.luogu.com.cn/problem/P4395
// Time    : 2026-12-14 07:29:28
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
template<typename T> void Unique(T &&a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename T> void Reverse(T &&a) { reverse(a.begin(), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}

void F(const vst &f, vst &ex) {
    szt n = f.size();
    vst pre, suf;
    pre = suf = f;
    for (szt i = 1; i < n; i++) {
        Min(pre[i], pre[i - 1]);
        Min(suf[n - i - 1], suf[n - i]);
    }
    ex.assign(n, INF);
    for (szt i = 0; i < n; i++) {
        if (i) Min(ex[i], pre[i - 1]);
        if (i < n - 1) Min(ex[i], suf[i + 1]);
    }
}

auto Main(int = 0) {
    szt n;
    cin >> n;
    vector<vst> e(n + 1), f(n + 1), ex(n + 1);
    for (szt i = 1; i < n; i++) {
        szt u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    vst o(1, 1), siz(n + 1), fa(n + 1);
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        siz[u] = 1;
        for (szt v : e[u]) {
            if (!siz[v]) o.push_back(v), siz[u]++, fa[v] = u;
        }
    }
    vst ro = o;
    Reverse(ro);
    for (szt u : ro) {
        szt s = max(2ull, siz[u]);
        f[u].assign(s + 1, INF);
        for (szt i = 1; i <= s; i++) {
            szt ans = i;
            for (szt v : e[u]) if (fa[v] == u) {
                ans += ex[v][i < ex[v].size() ? i : 0];
            }
            f[u][i] = ans;
        }
        F(f[u], ex[u]);
    } 
    return *min_element(f[1].begin() + 1, f[1].end());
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
