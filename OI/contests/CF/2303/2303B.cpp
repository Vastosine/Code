// Problem : B. Ooowl https://codeforces.com/contest/2303/problem/B
// Time    : 2026-12-22 22:37:59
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

auto Main(int = 0) {
    szt n, m;
    string s;
    cin >> n >> m >> s;
    if (n < 3) return 0ull;
    vst pre(n);
    szt w1 = 0, w2 = 0, l = 0;
    for (szt i = n - 1; ~i; i--) {
        if (!l && s[i] == 'l') l = i;
        if (i < n - 1 && s[i] == 'w') {
            if (!w1) w1 = i;
            if (!w2 && l) w2 = i;
        }
    }
    pre[0] = s[0] == 'o';
    for (szt i = 1; i < n; i++) {
        pre[i] = pre[i - 1] + (s[i] == 'o');
    }
    // cerr << w2 << " " << l << " " << w1 << "\n";
    if (!m) return w2 ? pre[w2 - 1] + 2 : 0;
    szt res = max({
        w2 ? min(pre[w2 - 1] + m, w2) + 2 : 0, 
        w1 ? min(pre[w1 - 1] + m - 1, w1) + 2 : 0, 
        l >= 2 ? min(pre[l - 2] + m - 1, l - 1) + 2 : 0, 
        m > 1 ? min(pre[n - 3] + m - 2, n - 2) + 2 : 0});
        return res;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        if (ans < 3) ans = 0;
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
