// Problem : P4516 [JSOI2018] 潜入行动 https://www.luogu.com.cn/problem/P4516
// Time    : 2026-12-14 10:26:50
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
template<typename T> void Unique(T &&a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename T> void Reverse(T &&a) { reverse(a.begin(), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}

auto Main(int = 0) {
    szt n, k;
    cin >> n >> k;
    vector<vst> e;
    vst siz, fa;
    vector<vector<vst>> f(n + 1, vector<vst>(k + 1, vst(6)));

    auto sum = [&] (auto &&x) {
        szt sum = 0;
        for (auto &i : x) sum += i;
        return sum;
    };
    assign(n + 1, e, siz, fa);
    for (szt i = 1; i < n; i++) {
        szt u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    vst o(1, 1);
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        siz[u] = 1;
        for (szt v : e[u]) {
            if (!siz[v]) fa[v] = u, o.push_back(v);
        }
    }
    vst ro = o;
    Reverse(ro);
    vst tmp;
    for (szt u : ro) {
        siz[fa[u]] += siz[u];
        f[u][0][0] = f[u][1][2] = f[u][0][1] = f[u][1][3] = f[u][0][4] = f[u][1][5] = 1;
        szt cur = 1;
        for (szt v : e[u]) if (fa[v] == u) {
            for (szt i = min(k, cur); ~i; i--) {
                tmp = f[u][i];
                for (auto &x : f[u][i]) x = 0;
                for (szt j = 0; j <= siz[v] && i + j <= k; j++) {
                    f[u][i + j][0] += tmp[0] * f[v][j][1];
                    f[u][i + j][1] += (tmp[1]) * (f[v][j][1] + f[v][j][3]);
                    f[u][i + j][4] += tmp[4] * (f[v][j][1]);
                    f[u][i + j][2] += tmp[2] * (f[v][j][0] + f[v][j][1]);
                    f[u][i + j][3] += (tmp[3]) * sum(f[v][j]);
                    f[u][i + j][5] += tmp[5] * (f[v][j][0] + f[v][j][1]);
                }
            }
            cur += siz[v];
        }
        for (szt i = 0; i <= min(k, cur); i++) {
            f[u][i][1] -= f[u][i][4];
            f[u][i][3] -= f[u][i][5];
        }
    }
    return min(f[1][k][1], f[1][k][3]);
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
