// Problem : P2534 [AHOI2012] 铁盘整理 https://www.luogu.com.cn/problem/P2534
// Time    : 2026-12-09 11:00:07
#include <algorithm>
#include <iostream>
#include <set>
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

szt n;
vst goal;
szt h(const vst &a) {
    szt ans = 0;
    for (szt i = 1; i < n; i++) {
        ans += (a[i] > a[i - 1] ? a[i] - a[i - 1] : a[i - 1] - a[i]) != 1;
    }
    ans += a.back() != n - 1;
    return ans;
}

set<vst> vis;

pair<bool, szt> dfs(vst u, szt lim, szt step = 0) {
    if (!vis.insert(u).second) return {0, INF};
    szt cur = step + h(u); 
    if (cur > lim) return {0, cur};
    if (u == goal) return {1, cur};
    // cout << u << "\n";
    szt ret = INF;
    for (szt i = 1; i <= n; i++) {
        reverse(u.begin(), u.begin() + i);
        auto [p, q] = dfs(u, lim, step + 1);
        if (p) return {p, q};
        Min(ret, q);
        reverse(u.begin(), u.begin() + i);
    }
    return {0, ret};
}

void f(vst &a) {
    vst p = a;
    Sort(p);
    for (auto &i : a) i = lower_bound(p.begin(), p.end(), i) - p.begin();
}

auto Main(int = 0) {
    cin >> n;
    vst a(n);
    cin >> a;
    f(a);
    goal = a;
    Sort(goal);
    szt lim = h(a);
    while (true) {
        auto [p, q] = dfs(a, lim);
        if (p) return q;
        lim = max(lim + 1, q);
        vis.clear();
        // cout << "\n";
    }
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
