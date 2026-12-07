// Problem : C. Double Split Experiment https://codeforces.com/contest/2294/problem/C
// Time    : 2026-12-05 22:35:15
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

szt Main(int = 0) {
    szt n;
    cin >> n;
    vll a(n), suf;
    cin >> a;
    suf = a;
    for (szt i = 1; i < n; i++) a[i] += a[i - 1];
    for (szt i = n - 1; i; i--) suf[i - 1] += suf[i];
    ll sum = a.back();
    auto calc = [&] (ll pre, ll suf) {
        szt ans = 0;
        for (szt i = 0, c = 0; i < n - 1; i++) {
            if (sum - a[i] == suf) ans += c;
            c += a[i] == pre;
        }
        return ans;
    };
    ll up = abs(sum + 1);
    szt ans = 0;
    bool neg = sum + 1 < 0;
    if (up == 0) {
        for (szt i = 0, c = 0; i < n - 1; i++) {
            ans += c;
            c += a[i] == -1;
        }
        for (szt i = n - 1, c = 0; i; i--) {
            ans += c;
            c += suf[i] == -1;
        }
        return ans - calc(-1, -1);
    }
    for (ll i = 1; i * i <= up; i++) {
        if (up % i) continue;
        ll j = up / i;
        if (neg) j = -j;
        ans += calc(i - 1, j - 1) + calc(-1 - i, -1 - j);
        if (i * i < up) ans += calc(-1 + j, -1 + i) + calc(-1 - j, -1 - i);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
