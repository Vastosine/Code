// Problem : P1514 [NOIP 2010 提高组] 引水入城 https://www.luogu.com.cn/problem/P1514
// Time    : 2026-12-08 15:16:22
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
    vector<vst> a(n + 2, vst(m + 2, INF)), r(m + 1);
    vst L(m + 1, m + 1), R(m + 1);
    for (szt i = 1; i <= n; i++) {
        for (szt j = 1; j <= m; j++) {
            cin >> a[i][j];
        }
    }
    vector<pst> lst;
    for (szt i = 1; i <= m; i++) {
        // cerr << i << "\n";
        if (((i > 1 && a[1][i] < a[1][i - 1]) || (i < m && a[1][i] < a[1][i + 1])) && n > 1) continue;
        vector<pst> o(1, {1, i});
        vector<vb> vis(n + 1, vb(m + 1));
        vis[1][i] = 1;
        for (szt j = 0; j < o.size(); j++) {
            auto [x, y] = o[j];
            for (ll dx : {0, 1}) {
                ll dy = !dx;
                for (ll f : {-1, 1}) {
                    szt nx = x + dx * f, ny = y + dy * f;
                    if (a[nx][ny] < a[x][y] && !vis[nx][ny]) {
                        vis[nx][ny] = 1;
                        o.push_back({nx, ny});
                    }
                }
            }
        }
        for (szt j = 1; j <= m; j++) {
            if (vis[n][j]) r[j].push_back(i), Min(L[i], j), Max(R[i], j);
        }
        lst.push_back({L[i], R[i]});
    }
    // cout << r << "\n";
    szt cnt = 0;
    for (szt i = 1; i <= m; i++) {
        cnt += r[i].empty();
    }
    if (cnt) return cout << "0\n" << cnt, 0;
    Sort(lst);
    vst pre(m + 1, m + 1), f(m + 1, INF);
    for (auto &[u, v] : lst) {
        Min(pre[v], u);
    }
    f[0] = 0;
    for (szt i = 1; i <= m; i++) {
        if (pre[i] > m) continue;
        for (szt j = pre[i] - 1; j < i; j++) {
            Min(f[i], f[j] + 1);
        }
    }
    cout << "1\n" << f[m];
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
