// Problem : P4170 [CQOI2007] 涂色 https://www.luogu.com.cn/problem/P4170
// Time    : 2026-12-10 13:23:29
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
    string s;
    cin >> s;
    szt n = s.length();
    vector<vector<vst>> f(n, vector<vst>(n, vst(27, INF)));
    auto same = [&] (szt l, szt r) {
        for (szt i = l + 1; i <= r; i++) if (s[i] != s[i - 1]) return false;
        return true;
    };
    auto left = [&] (szt x) {
        for (szt i = x - 1; ; i--) if (!~i || s[i] != s[x]) return i;
    };
    auto right = [&] (szt x) {
        for (szt i = x + 1; ; i++) if (i == n || s[i] != s[x]) return i;
    };
    for (szt d = 0; d < n; d++) {
        for (szt l = 0, r = d; r < n; r++, l++) {
            for (szt c = 0; c < 27; c++) {
                if (same(l, r)) {
                    f[l][r][c] = c != s[l] - 'A';
                } else {
                    szt L = right(l), R = left(r);
                    if (s[l] == s[r]) Min(f[l][r][c], f[L][R][s[l] - 'A'] + (s[l] - 'A' != c));
                    if (s[l] == c) Min(f[l][r][c], f[L][r][c]);
                    if (s[r] == c) Min(f[l][r][c], f[l][R][c]);
                    for (szt k = l; k < r; k++) {
                        Min(f[l][r][c], 
                            min({f[l][k][c], f[l][k][s[l] - 'A'] + 1, f[l][k][s[k] - 'A'] + 1}) +
                            min({f[k + 1][r][c], f[k + 1][r][s[r] - 'A'] + 1, f[k + 1][r][s[k + 1] - 'A'] + 1})
                        );
                    }
                }
            }
        }
    }
    return f[0][n - 1][26];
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
