// Problem : P4158 [SCOI2009] 粉刷匠 https://www.luogu.com.cn/problem/P4158
// Time    : 2026-12-10 09:06:44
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

auto dp(const string &str) {
    szt n = str.length();
    vector<vst> f(n + 1, vst(n + 1));
    vst s[2];
    assign(n + 1, s[0], s[1]);
    for (szt i = 1; i <= n; i++) {
        s[0][i] = s[0][i - 1];
        s[1][i] = s[1][i - 1];
        s[str[i - 1] - '0'][i]++;
    } 
    auto mx = [&] (szt l, szt r) {
        szt c0 = s[0][r], c1 = s[1][r];
        if (l) c0 -= s[0][l - 1], c1 -= s[1][l - 1];
        return max(c0, c1);
    };
    for (szt i = 1; i <= n; i++) {
        for (szt j = 1; j <= n; j++) {
            for (szt k = 0; k < i; k++) {
                Max(f[i][j], f[k][j - 1] + mx(k + 1, i));
            }
        }
    }
    return f.back();
}

auto Main(int = 0) {
    szt n, m, t;
    cin >> n >> m >> t;
    Min(t, n * m);
    vector<string> s(n);
    cin >> s;
    vector<vst> g;
    for (auto &i : s) g.push_back(dp(i));
    vector<vst> f(n + 1, vst(t + 1));
    for (szt i = 1; i <= n; i++) {
        for (szt j = 1; j <= t; j++) {
            for (szt k = 0; k <= j; k++) {
                if (j - k < g[i - 1].size()) Max(f[i][j], f[i - 1][k] + g[i - 1][j - k]);
            }
        }
    }
    return f[n][t];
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
