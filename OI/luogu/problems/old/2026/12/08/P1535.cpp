// Problem : P1535 [USACO08MAR] Cow Travelling S https://www.luogu.com.cn/problem/P1535
// Time    : 2026-12-08 15:51:38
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

const int dir[][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

auto Main(int = 0) {
    szt n, m, t;
    cin >> n >> m >> t;
    vector<string> a(n);
    cin >> a;
    pst st, ed;
    cin >> st >> ed;
    st.first--;
    st.second--;
    vector<vst> cur(n, vst(m)), nxt;
    cur[st.first][st.second] = 1;
    while (t--) {
        nxt.assign(n, vst(m));
        for (szt x = 0; x < n; x++) {
            for (szt y = 0; y < m; y++) {
                if (cur[x][y]) {
                    for (auto &[dx, dy] : dir) {
                        szt nx = x + dx, ny = y + dy;
                        if (nx >= n || ny >= m || a[nx][ny] == '*') continue;
                        nxt[nx][ny] += cur[x][y];
                    }
                }
            }
        }
        cur = nxt;
    }
    return cur[ed.first - 1][ed.second - 1];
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
