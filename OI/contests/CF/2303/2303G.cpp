// Problem : G. Acyclic to Acyclic https://codeforces.com/contest/2303/problem/G
// Time    : 2026-12-22 22:38:01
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
template<typename T> void Unique(T &&a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename T> void Reverse(T &&a) { reverse(a.begin(), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    set<pst> e;
    vector<vst> e1;
    vector<vector<pst>> e2;
    vst in;
    assign(n + 1, in, e1, e2);
    for (szt i = 0; i < m; i++) {
        szt u, v;
        cin >> u >> v;
        in[v]++;
        e1[u].push_back(v);
        e.insert({u, v});
    }
    auto no = [&] () {
        cout << -1 << "\n";
    };
    for (szt i = 0; i < m; i++) {
        szt u, v;
        cin >> u >> v;
        szt k = e.find({u, v}) == e.end() ? e.find({v, u}) == e.end() ? 2 : 1 : 0;
        if (k == 2) return no(), 0;
        if (!k) swap(u, v);
        e2[v].push_back({u, k});
    }
    for (szt u = 1; u <= n; u++) {
        Sort(e1[u]);
        Sort(e2[u]);
        if (e1[u].size() != e2[u].size()) return no(), 0;
        for (szt i = 0; i < e1[u].size(); i++) {
            if (e1[u][i] != e2[u][i].first) return no(), 0;
        }
    }
    vst o;
    for (szt i = 1; i <= n; i++) {
        if (!in[i]) o.push_back(i);
    }
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        for (szt v : e1[u]) {
            if (!--in[v]) o.push_back(v);
        }
    }
    vector<pst> ans;
    for (szt i = o.size() - 1; ~i; i--) {
        szt u = o[i];
        for (auto &[v, w] : e2[u]) {
            if (w) ans.push_back({u, v});
        }
    }
    cout << ans.size() << "\n";
    for (auto &[u, v] : ans) cout << u << " " << v << "\n";
    return 0;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        // cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
