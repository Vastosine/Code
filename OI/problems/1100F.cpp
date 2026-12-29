// Problem : F. Ivan and Burgers https://codeforces.com/problemset/problem/1100/F
// Time    : 2026-12-29 11:58:09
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
    szt n;
    cin >> n;
    vst a(n);
    cin >> a;
    vector<vst> p(n, vst(20)), pos(n, vst(20));
    for (szt i = 0; i < n; i++) {
        if (i) p[i] = p[i - 1], pos[i] = pos[i - 1];
        szt id = i, x = a[i];
        for (szt j = 19; ~j; j--) {
            if (!((x >> j) & 1)) continue;
            if (!p[i][j]) {
                p[i][j] = x;
                pos[i][j] = id;
                break;
            }
            if (id > pos[i][j]) {
                swap(id, pos[i][j]);
                swap(x, p[i][j]);
            }
            x ^= p[i][j];
        }
    }
    // cout << p << "\n\n" << pos << "\n";
    szt q;
    cin >> q;
    while (q--) {
        szt l, r;
        cin >> l >> r;
        l--, r--;
        szt res = 0;
        for (szt i = 19; ~i; i--) {
            if (pos[r][i] >= l) res = max(res, res ^ p[r][i]);
        }
        cout << res << "\n";
    }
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
