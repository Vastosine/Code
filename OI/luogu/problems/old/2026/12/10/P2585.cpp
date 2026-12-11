// Problem : P2585 [ZJOI2006] 三色二叉树 https://www.luogu.com.cn/problem/P2585
// Time    : 2026-12-10 19:11:03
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

string s;
vector<vst> e;

szt dfs(szt u = 0, szt pos = 0) {
    e.push_back({});
    for (szt i = 0, c = s[pos] - '0'; i < c; i++) {
        e[u].push_back(e.size());
        pos = dfs(e.size(), pos + 1);
    }
    return pos;
}

auto Main(int = 0) {
    cin >> s;
    dfs();
    szt n = s.length();
    vector<vector<vst>> f(n, vector<vst>(3, vst(2)));
    for (szt u = n - 1; ~u; u--) {
        for (szt c = 0; c < 3; c++) {
            f[u][c][1] = INF;
            for (szt mode = 0; mode < 2; mode++) {
                auto F = [&] (szt &x, szt y) {
                    return x = (x > y) ^ mode ? x : y;
                };
                if (e[u].empty()) f[u][c][mode] = 0;
                if (e[u].size() == 1) {
                    szt v = e[u][0];
                    for (szt i = 0; i < 3; i++) {
                        if (i != c) F(f[u][c][mode], f[v][i][mode]);
                    }
                } else if (e[u].size() == 2) {
                    szt v = e[u][0], w = e[u][1];
                    for (szt i = 0; i < 3; i++) {
                        if (i != c) {
                            szt j = 3 - c - i;
                            F(f[u][c][mode], f[v][i][mode] + f[w][j][mode]);
                        }
                    }
                }
                f[u][c][mode] += !c;
            }
        }
    }
    szt mx = 0, mn = n;
    for (szt i = 0; i < 3; i++) {
        Max(mx, f[0][i][0]);
        Min(mn, f[0][i][1]);
    }
    return vst{mx, mn};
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
