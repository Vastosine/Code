// Problem : P3195 [HNOI2008] 玩具装箱 https://www.luogu.com.cn/problem/P3195
// Time    : 2026-12-02 18:48:45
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

szt sqr(ll x) { return x * x; }

auto Main(int = 0) {
    szt n, L;
    cin >> n >> L;
    vst pre(n + 1), s(n + 1);
    for (szt i = 1; i <= n; i++) cin >> pre[i], pre[i] += pre[i - 1], s[i] = pre[i] + i;
    vst f(n + 1, INF);
    f[0] = 0;
    vector<pst> q;
    szt qf = 0;
    auto toPoint = [&] (szt x) { return pst{s[x], s[x] * s[x] + f[x]}; };
    auto needPop = [&] (const pst &p, const pst &q, ll k) {
        ll dy = q.second - p.second, dx = q.first - p.first;
        if (dx < 0) dy = -dy, dx = -dx;
        return dy < dx * k;
    };
    auto needPopBack = [&] (const pst &p, const pst &q, const pst &r) {
        ll dy = q.second - p.second, dx = q.first - p.first, DY = r.second - q.second, DX = r.first - q.first;
        if (dx < 0) dy = -dy, dx = -dx;
        if (DX < 0) DY = -DY, DX = -DX;
        return dy * DX > dx * DY;
    };
    q.push_back(toPoint(0));
    for (szt i = 1; i <= n; i++) {
        ll k = -2 * (L + 1 - s[i]);
        while (qf + 1 < q.size() && needPop(q[qf], q[qf + 1], k)) qf++;
        f[i] = q[qf].second - q[qf].first * k + sqr((ll) L + 1 - (ll) s[i]);
        pst p = toPoint(i);
        while (qf + 1 < q.size() && needPopBack(q[q.size() - 2], q.back(), p)) q.pop_back();
        q.push_back(p);
        // cout << f[i] << "\n";
    }
    queue<int> g;
    g[2];
    return f[n];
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
