// Problem : Hidden Polygon https://ac.nowcoder.com/acm/contest/144833/I
// Time    : 2026-12-05 14:46:45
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

szt cnt;

pll query(pll x, pll y) {
    cnt++;
    ll v = y.first - x.first, u = -(y.second - x.second);
    cout << "? " << u << " " << v << "\n";
    pll res;
    cin >> res;
    return res;
}

vector<pll> ans;
void solve(pll x, pll y) {
    pll z = query(x, y);
    if (z == x || z == y) return;
    ans.push_back(z);
    solve(x, z);
    solve(z, y);
}

auto Main(int = 0) {
    pll R, L;
    cout << "? 1 0\n";
    cin >> R;
    cout << "? -1 0\n";
    cin >> L;
    ans.push_back(L);
    ans.push_back(R);
    solve(L, R);
    solve(R, L);
    cout << "! " << ans.size() << "\n";
    for (auto &[u, v] : ans) cout << u << " " << v << "\n";
    // cerr << cnt + 2 << "\n";
    return 0;
}

int main() {
    cout.flush();
    // ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        // cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
