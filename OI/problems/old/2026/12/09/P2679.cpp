// Problem : P2679 [NOIP 2015 提高组] 子串 https://www.luogu.com.cn/problem/P2679
// Time    : 2026-12-09 19:46:00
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

const szt M = 1e9 + 7;
using v2 = vector<vst>;
using v3 = vector<v2>;
using v4 = vector<v3>;

auto Main(int = 0) {
    szt n, m, k;
    cin >> n >> m >> k;
    string a(n + 1, 0), b(m + 1, 0);
    for (szt i = 1; i <= n; i++) {
        cin >> a[i];
    }

    for (szt i = 1; i <= m; i++) {
        cin >> b[i];
    }

    v3 ini(m + 1, v2(k + 1, vst(2)));
    v4 f(2, ini);
    f[0][0][0][0] = 1;

    for (szt i = 1; i <= n; i++) {
        f[i & 1] = ini;
        for (szt j = 0; j <= m; j++) {
            for (szt t = 0; t <= k; t++) {
                szt p = (i - 1) & 1;
                (f[i & 1][j][t][0] = f[p][j][t][0] + f[p][j][t][1]) %= M;
                if (j && t && a[i] == b[j]) {
                    (f[i & 1][j][t][1] = f[p][j - 1][t][1] + f[p][j - 1][t - 1][1] + f[p][j - 1][t - 1][0]) %= M;
                }
            }
        }
    }
    return (f[n & 1][m][k][0] + f[n & 1][m][k][1]) % M;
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
