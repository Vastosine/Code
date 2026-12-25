// Problem : P3067 [USACO12OPEN] Balanced Cow Subsets G https://www.luogu.com.cn/problem/P3067
// Time    : 2026-12-08 17:38:55
#include <algorithm>
#include <iostream>
#include <map>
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
    szt n;
    cin >> n;
    vst a(n);
    cin >> a;
    szt N = 1 << n;
    auto F = [&] (szt mask) {
        szt s = 0;
        for (szt j = 0; j < n; j++) {
            if (mask & (1 << j)) s += a[j];
        }
        return s;
    };
    vst f(N);
    for (szt i = 1; i < N; i++) {
        f[i] = F(i);
    }
    auto get = [&] (szt mask) {
        map<ll, vst> ans;
        ans[0].push_back(0);
        for (szt i = mask; ; i = (i - 1) & mask) {
            for (szt M = mask ^ i, j = M; ; j = (j - 1) & M) {
                if (i || j) ans[(ll) f[i] - (ll) f[j]].push_back(i | j);
                if (!j) break;
            }
            if (!i) break;
        }
        return ans;
    };
    map<ll, vst> l = get((1 << (n / 2)) - 1), r = get((N - 1) ^ ((1 << (n / 2)) - 1));
    vb is(N);
    szt ans = 0;
    for (auto &[u, v] : l) {
        auto it = r.find(-u);
        if (it != r.end()) {
            for (szt i : v) {
                for (szt j : it->second) {
                    is[i | j] = 1;
                }
            }
        }
    }
    for (szt i = 1; i < N; i++) ans += is[i];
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
