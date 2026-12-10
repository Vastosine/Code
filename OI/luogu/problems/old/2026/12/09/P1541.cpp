// Problem : P1541 [NOIP 2010 提高组] 乌龟棋 https://www.luogu.com.cn/problem/P1541
// Time    : 2026-12-09 18:57:38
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

using v2 = vector<vst>;
using v3 = vector<v2>;
using v4 = vector<v3>;
using v5 = vector<v4>;

#define FOR(i, n) for (szt i = 0; i <= n; i++)

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vst a(n);
    cin >> a;
    vst c(4);
    while (m--) {
        szt x;
        cin >> x;
        c[x - 1]++;
    }
    v4 ini(c[0] + 2, v3(c[1] + 2, v2(c[2] + 2, vst(c[3] + 2))));
    v5 f(5, ini);
    szt ans = f[0][0][0][0][0] = 0;
    for (szt i = 0; i < n; i++) {
        // f[i % 5] = ini;
        FOR(x, c[0]) {
            FOR(y, c[1]) {
                FOR(z, c[2]) {
                    FOR(w, c[3]) {
                        auto &F = f[i % 5][x][y][z][w];
                        if (!F && i + x + y + z + w) continue;
                        F += a[i];
                        Max(ans, F);
                        Max(f[(i + 1) % 5][x + 1][y][z][w], F);
                        Max(f[(i + 2) % 5][x][y + 1][z][w], F);
                        Max(f[(i + 3) % 5][x][y][z + 1][w], F);
                        Max(f[(i + 4) % 5][x][y][z][w + 1], F);
                        F = 0;
                    }
                }
            }
        }
    }
    return ans;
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
