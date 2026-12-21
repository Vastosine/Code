// Problem : T478111 「ICerOI Round 2」错题 https://www.luogu.com.cn/problem/T478111?contestId=301310
// Time    : 2026-12-12 14:00:10
#include <algorithm>
#include <iostream>
#include <set>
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
    szt n, m, q;
    cin >> n >> m >> q;
    vector<pst> a(n * m + 1);
    szt cnt = 0;
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < m; j++) {
            a[++cnt] = {i, j};
        }
    }
    while (q--) {
        szt u, v;
        cin >> u >> v;
        swap(a[u], a[v]);
    }
    auto check = [&] (szt x) {
        set<szt> p, q;
        for (szt i = 1; i <= x; i++) {
            for (szt j = 1; j <= x; j++) {
                if (a[i].first > a[j].first && a[i].second < a[j].second) {
                    p.insert(i);
                    q.insert(j);
                }
            }
        }
        return p.size() <= 1 || q.size() <= 1;
    };
    szt l = 0, r = min(n * m + 1, n + m + 1);
    while (l < r - 1) {
        szt x = (l + r) >> 1;
        if (check(x)) l = x;
        else r = x;
    }
    return l;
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
