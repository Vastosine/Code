// Problem : P1352 没有上司的舞会 https://www.luogu.com.cn/problem/P1352
// Time    : 2026-12-10 18:00:19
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
    szt n;
    cin >> n;
    vll a;
    vst fa;
    vector<vst> s;
    assign(n + 1, a, fa, s);
    for (szt i = 1; i <= n; i++) cin >> a[i];
    for (szt i = 1; i < n; i++) {
        szt u, v;
        cin >> u >> v;
        fa[u] = v;
        s[v].push_back(u);
    }
    vector<vll> f(n + 1, vll(2));
    szt rt = min_element(fa.begin() + 1, fa.end()) - fa.begin();
    vst o(1, rt);
    for (szt i = 0; i < n; i++) {
        szt u = o[i];
        for (szt v : s[u]) {
            o.push_back(v);
        }
    }
    for (szt i = n - 1; ~i; i--) {
        szt u = o[i];
        f[u][1] += a[u];
        f[fa[u]][0] += max(f[u][0], f[u][1]);
        f[fa[u]][1] += f[u][0];
    }
    return max(f[rt][0], f[rt][1]);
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
