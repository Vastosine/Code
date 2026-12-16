// Problem : P3435 [POI 2006] OKR-Periods of Words https://www.luogu.com.cn/problem/P3435
// Time    : 2026-12-15 08:47:40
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

vst getNext(const string &s) {
    szt n = s.length();
    vst nxt(n);
    for (szt i = 1; i < n; i++) {
        szt x = nxt[i - 1];
        while (x && s[x] != s[i]) x = nxt[x - 1];
        nxt[i] = x + (s[x] == s[i]);
    }
    return nxt;
}

auto Main(int = 0) {
    szt n;
    string s;
    cin >> n >> s;
    vst nxt = getNext(s);
    szt ans = 0;
    // cerr << nxt;
    vst f(n);
    for (szt i = 1; i < n; i++) {
        f[i] = nxt[i];
        while (f[i] && f[f[i] - 1]) f[i] = f[f[i] - 1];
    }
    // cerr << f << "\n";
    for (szt i = 0; i < n; i++) {
        szt y = f[i];
        // while (y && nxt[y - 1]) y = nxt[y - 1];
        szt x = i - y + 1;
        // cerr << (i) / x * x << " ";
        ans += (i) / x * x;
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
