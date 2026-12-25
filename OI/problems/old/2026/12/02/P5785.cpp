// Problem : P5785 [SDOI2012] 任务安排 https://www.luogu.com.cn/problem/P5785
// Time    : 2026-12-02 19:52:29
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

pll getK(const pll &p, const pll &q) {
    auto [dy, dx] = pll{q.second - p.second, q.first - p.first};
    if (dx < 0) dx = -dx, dy = -dy;
    return {dy, dx};
}

bool cmp(const pll &p, const pll &q) {
    return p.first * q.second < p.second * q.first;
}

auto Main(int = 0) {
    szt n, s;
    cin >> n >> s;
    vst t, c, pret, prec, sufc(n + 2);
    assign(n + 1, t, c, pret, prec);
    for (szt i = 1; i <= n; i++) {
        cin >> t[i] >> c[i];
        pret[i] = pret[i - 1] + t[i];
        prec[i] = prec[i - 1] + c[i];
    }
    for (szt i = n; i; i--) sufc[i] = sufc[i + 1] + c[i];
    vll f(n + 1, INF);
    f[0] = 0;
    auto toPoint = [&] (szt i) { return pll{prec[i], f[i]}; };
    vector<pll> q, ks;
    q.push_back(toPoint(0));
    for (szt i = 1; i <= n; i++) {
        ll k = s + pret[i];
        auto it = lower_bound(ks.begin(), ks.end(), pll{k, 1}, cmp) - ks.begin();
        f[i] = q[it].second - q[it].first * k + sufc[i + 1] * s + k * prec[i];
        pll p = toPoint(i);
        while (!ks.empty() && !cmp(ks.back(), getK(q.back(), p))) q.pop_back(), ks.pop_back();
        ks.push_back(getK(q.back(), p));
        q.push_back(p);
        // cout << f[i] << "\n";
    }
    return f.back();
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
