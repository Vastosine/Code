// Problem : $name$ $url$
// Time    : $date$ $time$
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
    
const int dir[][2] = {{1, 0}, {-1, 0}, {0, -1}, {0, 1}};

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vector<string> a(n);
    vector<vb> vis(n, vb(m));
    cin >> a;
    szt cnt = 0, ans = 0;
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < m; j++) {
            if (!vis[i][j] && a[i][j] != '0') {
                cnt++;
                vector<pst> o(1, {i, j});
                vis[i][j] = 1;
                bool has = 0;
                for (szt I = 0; I < o.size(); I++) {
                    auto [x, y] = o[I];
                    if (a[x][y] > '1') has = 1;
                    for (auto &[dx, dy] : dir) {
                        szt nx = x + dx, ny = y + dy;
                        if (nx >= n || ny >= m || a[nx][ny] == '0' || vis[nx][ny]) continue;
                        o.push_back({nx, ny});
                        vis[nx][ny] = 1;
                    }
                }
                ans += has;
            }
        }
    }
    return vst{cnt, ans};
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
