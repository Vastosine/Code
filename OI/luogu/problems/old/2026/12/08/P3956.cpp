// Problem : P3956 [NOIP 2017 普及组] 棋盘 https://www.luogu.com.cn/problem/P3956
// Time    : 2026-12-08 14:53:57
#include <algorithm>
#include <iostream>
#include <queue>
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

vector<vst> a;
szt m, n;

auto Main(int = 0) {
    cin >> m >> n;
    a.assign(m + 1, vst(m + 1));
    while (n--) {
        szt x, y, c;
        cin >> x >> y >> c;
        a[x][y] = c + 1;
    }
    struct Point {
        szt x, y, c;
        bool operator<(const Point &p) const { return x < p.x; }
    };
    priority_queue<pair<ll, Point>> q;
    q.push({0, {1, 1, a[1][1]}});
    vector<vector<vb>> vis(m + 1, vector<vb>(m + 1, vb(3)));
    vector<vector<vst>> dis(m + 1, vector<vst>(m + 1, vst(3, INF)));
    dis[1][1][a[1][1]] = 0;
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        auto &[x, y, c] = u;
        if (vis[x][y][c]) continue;
        vis[x][y][c] = 1;
        for (ll dx : {0, 1}) {
            ll dy = !dx;
            for (ll f : {1, -1}) {
                szt nx = x + dx * f, ny = y + dy * f;
                if (nx > m || nx < 1 || ny > m || ny < 1 || !(a[x][y] || a[nx][ny])) continue;
                if (szt nc = a[nx][ny]) {
                    if (ll nd = dis[x][y][c] + (c != a[nx][ny]); nd < dis[nx][ny][nc]) {
                        dis[nx][ny][nc] = nd;
                        q.push({-nd, {nx, ny, nc}});
                    }
                } else {
                    if (ll nd = dis[x][y][c] + 2; nd < dis[nx][ny][c]) {
                        dis[nx][ny][c] = nd;
                        q.push({-nd, {nx, ny, c}});
                    }
                }
            }
        }
    }
    ll ans = *min_element(dis[m][m].begin(), dis[m][m].end());
    return ans == INF ? -1 : ans;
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
