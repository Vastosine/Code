// Problem : P3599 Koishi Loves Construction https://www.luogu.com.cn/problem/P3599
// Time    : 2026-12-08 10:32:46
#include <algorithm>
#include <cmath>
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

vst Main1(int = 0) {
    szt n;
    cin >> n;
    if ((n & 1) && n > 1) return {0};
    vst ans(1, 2);
    for (szt i = 0; i < n; i++) {
        ans.push_back(i & 1 ? i : n - i);
    }
    return ans;
}

bool check(szt n) {
    if (n == 1 || n == 4) return true;
    for (szt p = 2; p * p <= n; p++) if (n % p == 0) return false;
    return true;
}


const int M = 1e9 + 7;
ll qpow(ll x, ll n, int m = M) {
    x = (x % m + m) % m;
    ll res = 1;
    while (n) {
        if (n & 1) (res *= x) %= m;
        x = x * x % m;
        n >>= 1;
    }
    return res % m;
}

// m need to be prime
ll inv(ll x, int m = M) {
    return qpow(x, m - 2, m);
}

vst Main2(int = 0) {
    szt n;
    cin >> n;
    if (!check(n)) return {0};
    if (n == 1) return {2, 1};
    if (n == 4) return {2, 1, 3, 2, 4};
    vst ans(1, 2);
    ans.push_back(1);
    for (szt i = 2; i < n; i++) {
        ans.push_back(i * inv(i - 1, n) % n);
    }
    ans.push_back(n);
    return ans;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1, k = 0;
    cin >> k >> C;
    auto f = {Main1, Main2};
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = f.begin()[k - 1](c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
