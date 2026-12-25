// Problem : P1850 [NOIP 2016 提高组] 换教室 https://www.luogu.com.cn/problem/P1850//// Time    : 2026-12-22 12:21:07
#include <algorithm>
#include <iomanip>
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

using vd = vector<double>;

auto Main(int = 0) {
    szt n, m, p, q;
    cin >> n >> m >> p >> q;
    vector<vst> dis(p + 1, vst(p + 1, INF)), a(2, vst(n));
    vd k(n);
    cin >> a >> k;
    for (szt i = 1; i <= p; i++) dis[i][i] = 0;
    while (q--) {
        szt u, v, w;
        cin >> u >> v >> w;
        dis[u][v] = dis[v][u] = min({dis[u][v], dis[v][u], w});
    }
    for (szt K = 1; K <= p; K++) {
        for (szt u = 1; u <= p; u++) {
            for (szt v = 1; v <= p; v++) if (dis[u][K] < INF && dis[K][v] < INF) {
                Min(dis[u][v], dis[u][K] + dis[K][v]);
            }
        }
    }

    auto getD = [&] (auto &&u, auto && pu, auto &&v, auto &&pv) {
        double ans = 0;
        for (szt i = 0; i < 2; i++) {
            for (szt j = 0; j < 2; j++) {
                ans += pu[i] * pv[j] * dis[u[i]][v[j]];
            }
        }
        return ans;
    };

    vector<vd> ini = vector<vd>(m + 1, vd(2, 1e20));
    vector<vector<vd>> f(2, ini);
    f[0][0][0] = 0;
    if (m) f[0][1][1] = 0;
    for (szt i = 0; i < n - 1; i++) {
        f[!(i & 1)] = ini;
        for (szt j = 0; j <= m; j++) {
            vst u = {a[0][i], a[1][i]}, v = {a[0][i + 1], a[1][i + 1]};
            for (szt t = 0; t < 2; t++) if (f[i & 1][j][t] < 1e18) {
                vd pu = t ? vd{1 - k[i], k[i]} : vd{1, 0};
                for (szt x = 0; x < 2 && j + x <= m; x++) {
                    vd pv = x ? vd{1 - k[i + 1], k[i + 1]} : vd{1, 0};
                    Min(f[!(i & 1)][j + x][x], f[i & 1][j][t] + getD(u, pu, v, pv));
                }
            }
        }
        // cout << f[i + 1] << "\n\n";
    } 
    double ans = 1e20;
    for (auto &i : f[!(n & 1)]) {
        Min(ans, min(i[0], i[1]));
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << fixed << setprecision(2) << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
