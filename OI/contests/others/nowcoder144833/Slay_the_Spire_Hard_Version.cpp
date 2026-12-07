// Problem : Slay the Spire (Hard Version) https://ac.nowcoder.com/acm/contest/144833/J
// Time    : 2026-12-05 13:55:18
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
    szt n;
    cin >> n;
    vst a, b, c;
    assign(n + 1, a, b, c);
    for (szt i = 1; i <= n; i++) cin >> a[i] >> b[i] >> c[i];
    vst f(n + 1, 0), pos(1, 0);
    vst g(n + 1, 0), gp;
    for (szt i = 1; i <= n; i++) {
        if (a[i] >= 3 && c[i]) {

        } else {
            if (c[i]) {
                szt add = 8 + 6 * !!a[i];
                
            }
        }
    }
    // vector<vll> f(n + 1, vll(50, -INF));
    // f[0][0] = 0;
    // for (szt i = 1; i <= n; i++) {
    //     for (szt j = 0; j <= 48; j++) {
    //         if (j && f[i - 1][j - 1] >= 0 && c[i]) {
    //             Max(f[i][j], f[i - 1][j - 1] + 8 + 4 * (j - 1 > 0) + 9 * (a[i] > 0));
    //             // Max(f[i][j - 1], f[i - 1][j - 1] + 8 + 4 * (j - 1 > 0) + 9 * (a[i] > 0));
    //         }
    //         if (f[i - 1][j + 1] >= 0) {
    //             Max(f[i][j], f[i - 1][j + 1] + 9 * min(a[i], 3ll));
    //         }
    //         if (!j && f[i - 1][j] >= 0) {
    //             Max(f[i][j], f[i - 1][j] + 6 * min(a[i], 3ll));
    //         }
    //         // cout << (f[i][j] >= 0 ? f[i][j] : -1) << " " ;
    //     }
    //     // cout << "\n";
    // }
    return *max_element(f[n].begin(), f[n].end());
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
