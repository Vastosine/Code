// Problem : P5665 [CSP-S 2019] 划分 https://www.luogu.com.cn/problem/P5665
// Time    : 2026-12-02 15:59:05
#include <algorithm>
#include <deque>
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
    szt n, t;
    cin >> n >> t;
    vst s(n + 1);
    if (t == 0) {
        for (szt i = 1; i <= n; i++) cin >> s[i];
    } else {
        szt x, y, z, m;
        cin >> x >> y >> z >> s[1] >> s[2] >> m;
        for (szt i = 3; i <= n; i++) s[i] = (x * s[i - 1] + y * s[i - 2] + z) & ((1ll << 30) - 1);
        vector<vst> c(m + 1, vst(3));
        for (szt i = 1; i <= m; i++) cin >> c[i];
        for (szt i = 1, j = 1; i <= n; i++) {
            if (i > c[j][0]) j++;
            s[i] = (s[i] % (c[j][2] - c[j][1] + 1)) + c[j][1];
        }
    }
    for (szt i = 1; i <= n; i++) s[i] += s[i - 1];
    struct P { szt F, S; __int128 G; };
    deque<P> q;
    q.push_back({0, 0, 0});
    szt tf;
    P tmp;
    __int128 ans = 0;
    for (szt i = 1; i <= n; i++) {
        while (!q.empty() && q.front().F + q.front().S <= s[i]) {
            tmp = q.front();
            q.pop_front();
        }
        q.push_front(tmp);
        tf = s[i] - tmp.S;
        ans = tmp.G + (__int128) tf * tf;
        while (!q.empty() && s[i] + tf <= q.back().F + q.back().S) q.pop_back();
        q.push_back({tf, s[i], ans});
    }
    // cout << f << "\n" << h << "\n";
    return ans;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        vst a;
        while (ans) {
            a.push_back(ans % 10);
            ans /= 10;
        }
        if (a.empty()) a.push_back(0);
        for (szt i = a.size() - 1; ~i; i--) cout << a[i];
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
