// Problem : E. Chain Reaction https://codeforces.com/contest/1954/problem/E
// Time    : 2026-12-27 09:41:33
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

vll solve(const vst &a, szt n) {
    vst c(n + 1);
    for (auto x : a) c[x]++;
    vll ans(n + 1);
    auto add = [&] (szt l, szt r, ll x) {
        ans[l] += x;
        if (r < n) ans[r + 1] -= x;
    };
    for (auto p : a) {
        for (szt l = 0, r; l < n; l = r) {
            ll x = (p - 1) / (l + 1) + 1;
            r = x > 1 ? (p - 1) / (x - 1) : n;
            add(l + 1, r, x);
        }
    }
    for (szt i = 1; i <= n; i++) ans[i] += ans[i - 1];
    return ans;
}

auto Main(int = 0) {
    szt n;
    cin >> n;
    vst a(n + 2);
    vst up, low;
    for (szt i = 1; i <= n; i++) {
        cin >> a[i];
    }
    a.erase(unique(a.begin(), a.end()), a.end());
    for (szt i = 1; i < a.size() - 1; i++) {
        if (a[i] > a[i - 1] && a[i] > a[i + 1]) up.push_back(a[i]);
        if (a[i] < a[i - 1] && a[i] < a[i + 1]) low.push_back(a[i]);
    }
    szt N = *max_element(a.begin(), a.end());
    vll p = solve(up, N);
    vll q = solve(low, N);
    // cerr << p << "\n" << q << "\n";
    for (szt i = 1; i <= N; i++) {
        cout << p[i] - q[i] << " ";
    }
    return "";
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
