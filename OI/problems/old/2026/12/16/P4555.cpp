// Problem : P4555 [国家集训队] 最长双回文串 https://www.luogu.com.cn/problem/P4555
// Time    : 2026-12-16 13:23:58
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

vst Manacher(const string &s) {
    szt m = s.length();
    string t(m * 2 + 1, '#');
    for (szt i = 0; i < m; i++) {
        t[i * 2 + 1] = s[i];
    }
    szt n = t.length();
    vst f(n);
    for (szt i = 0, c = 0, r = 0; i < n; i++) {
        szt x = i < r ? min(f[c * 2 - i], r - i) : 1;
        while (i >= x && i + x < n && t[i - x] == t[i + x]) x++;
        f[i] = x;
        if (i + x > r) r = i + x, c = i;
    }
    return f;
}

auto Main(int = 0) {
    string s;
    cin >> s;
    vst r = Manacher(s);
    vst pre(r.size()), suf(r.size());
    for (szt i = 0; i < r.size(); i++) {
        Max(pre[i + r[i] - 1], r[i] - 1);
        Max(suf[i - r[i] + 1], r[i] - 1);
    }
    // for (szt i = 1; i < pre.size(); i++) {
    //     Max(pre[i], pre[i - 1]);
    // }
    // for (szt i = suf.size() - 1; i; i--) {
    //     Max(suf[i - 1], suf[i]);
    // }
    for (szt i = 1; i < pre.size(); i++) {
        if (suf[i - 1]) Max(suf[i], suf[i - 1] - 1);
    }
    for (szt i = suf.size() - 1; i; i--) {
        if (pre[i]) Max(pre[i - 1], pre[i] - 1);
    }
    // cerr << r << "\n";
    szt ans = 0;
    // cerr << pre << "\n" << suf << "\n";
    for (szt i = 2; i < r.size() - 1; i += 2) Max(ans, pre[i] + suf[i]);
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
