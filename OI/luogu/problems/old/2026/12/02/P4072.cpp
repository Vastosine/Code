// Problem : P4072 [SDOI2016] 征途 https://www.luogu.com.cn/problem/P4072
// Time    : 2026-12-02 21:12:18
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

pll getK(const pll &p, const pll &q) {
    auto [dy, dx] = pll{q.second - p.second, q.first - p.first};
    if (dx < 0) dx = -dx, dy = -dy;
    return {dy, dx};
}

bool cmp(const pll &p, const pll &q) {
    return p.first * q.second < p.second * q.first;
}

ll sqr(ll x) { return x * x; }

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vll a(n + 1), pre(n + 1), s(n + 1);
    for (szt i = 1; i <= n; i++) cin >> a[i], pre[i] = pre[i - 1] + a[i], s[i] = pre[i] * m;
    vector<vll> f(n + 1, vll(m + 1, inf));
    f[0][0] = 0;
    for (szt j = 1; j <= m; j++) {
        deque<pll> q;
        auto toPoint = [&] (szt i) { return pll{s[i], f[i][j - 1] + s[i] * s[i]}; };
        q.push_back(toPoint(j - 1)); 
        for (szt i = j; i <= n; i++) {
            ll k = 2 * (s[i] - pre[n]);
            while (q.size() >= 2 && cmp(getK(q[0], q[1]), {k, 1})) q.pop_front();
            f[i][j] = sqr(s[i] - pre[n]) + q.front().second - k * q.front().first;
            pll p = toPoint(i);
            while (q.size() >= 2 && !cmp(getK(q[q.size() - 2], q.back()), getK(q.back(), p))) q.pop_back();
            q.push_back(p);
        }
    }
    return f[n][m] / m;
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
