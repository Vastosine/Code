// Problem : P1429 平面最近点对（加强版） https://www.luogu.com.cn/problem/P1429
// Time    : 2026-12-07 16:11:55
#include <algorithm>
#include <cmath>
#include <iomanip>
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

bool cmp(const pll &p, const pll &q) { return p.second < q.second; }
// #define double long double
auto Main(int = 0) {
    szt n;
    cin >> n;
    vector<pll> a(n);
    cin >> a;
    Sort(a);
    auto sqr = [&] (ll x) -> szt { return x * x; };
    auto Dis = [&] (auto &&p, auto &&q) -> szt {
        return sqr(p.first - q.first) + sqr(p.second - q.second);
    };
    auto dis = [&] (szt i, szt j) {
        return Dis(a[i], a[j]);
    };
    auto solve = [&] (auto &&f, szt l, szt r) -> szt {
        if (l + 2 == r) return dis(l, l + 1);
        if (l + 1 >= r) return 1e18;
        szt mid = (l + r) >> 1;
        szt ans = min(f(f, l, mid), f(f, mid, r));
        vector<pll> tmp;
        for (szt i = l; i < r; i++) {
            if (sqr(a[i].first - a[mid].first) <= (ans)) tmp.push_back(a[i]);
        }
        Sort(tmp, cmp);
        for (szt i = 0; i < tmp.size(); i++) {
            for (szt j = i + 1; j < tmp.size() && sqr(tmp[j].second - tmp[i].second) <= (ans); j++) {
                Min(ans, Dis(tmp[i], tmp[j]));
            }
        }
        return ans;
    };
    return solve(solve, 0, n);
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        // cout << fixed << setprecision(4) << sqrt(ans) << "\n";
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
