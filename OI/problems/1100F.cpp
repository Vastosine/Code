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

vst &getBasis(vst &p, const vst &a, bool reduce = 0) {
    for (szt x : a) {
        for (szt i = p.size() - 1; ~i; i--) {
            if (!((x >> i) & 1)) continue;
            if (!p[i]) {
                p[i] = x;
                break;
            }
            else x ^= p[i];
        }
    }
    if (reduce) for (szt i = 0; i < p.size(); i++) {
        for (szt j = i + 1; j < p.size(); j++) {
            if ((p[j] >> i) & 1) p[j] ^= p[i];
        }
    }
    return p;
}

vst getBasis(const vst &a, szt width = 64, bool reduce = 0) {
    vst p(width);
    return getBasis(p, a, reduce);
}

void mergeBasis(vst &p, const vst &q) {
    getBasis(p, q);
}

auto Main(int = 0) {
    szt n;
    cin >> n;
    vst a(n);
    cin >> a;
    vst lg(n + 1);
    for (szt i = 2; i <= n; i++) lg[i] = lg[i >> 1] + 1;
    szt D = lg[n];
    vector<vector<vst>> f(n, vector<vst>(D + 1));
    for (szt i = 0; i < n; i++) f[i][0] = getBasis({a[i]}, 20);
    for (szt d = 0; d < D; d++) {
        for (szt i = 0; i < n; i++) {
            f[i][d + 1] = f[i][d];
            if (szt p = i + (1 << d); p < n) mergeBasis(f[i][d + 1], f[p][d]);
        }
    }
    szt q;
    cin >> q;
    while (q--) {
        szt l, r;
        cin >> l >> r;
        l--;
        r--;
        szt d = lg[r - l + 1], t = 1 << d;
        auto res = f[l][d];
        mergeBasis(res, f[r - t + 1][d]);
        szt ans = 0;
        for (szt i = res.size() - 1; ~i; i--) ans = max(ans, ans ^ res[i]);
        cout << ans << "\n";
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
