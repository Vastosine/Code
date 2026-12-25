// Problem : P4072 [SDOI2016] 征途 https://www.luogu.com.cn/problem/P4072
// Time    : 2026-12-03 18:38:38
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
szt n, m;
vst a, pre, s, f, g, opt;

szt sqr(szt x, szt y) {
    szt z = x > y ? x - y : y - x;
    return z * z;
}

szt w(szt j, szt i) {
    return sqr(s[i] - s[j], pre[n]) + g[j];
}

void solve(szt l = 0, szt r = n, szt L = 0, szt R = n) {
    szt mid = (l + r) >> 1;
    f[mid] = INF;
    for (szt j = L; j <= R; j++) {
        if (szt z = w(j, mid); z < f[mid]) {
            f[mid] = z;
            opt[mid] = j;
        }
    }
    if (l < mid) solve(l, mid - 1, L, opt[mid]);
    if (r > mid) solve(mid + 1, r, opt[mid], R);
}

auto Main(int = 0) {
    cin >> n >> m;
    assign(n + 1, a, pre, s, f, g, opt);
    for (szt i = 1; i <= n; i++) {
        cin >> a[i];
        pre[i] = pre[i - 1] + a[i];
        s[i] = pre[i] * m;
    }
    g.assign(n + 1, INF);
    g[0] = 0;
    for (szt i = 1; i <= m; i++) {
        solve();
        g = f;
        cout << opt << "\n";
    }
    return f[n] / m;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
