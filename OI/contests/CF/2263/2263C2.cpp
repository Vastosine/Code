// Problem : C2. Floor of MEX (Hard Version) https://codeforces.com/contest/2263/problem/C2
// Time    : 2026-12-04 12:20:15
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

const szt M = 1e9 + 7;

auto Main(int = 0) {
    szt n;
    cin >> n;
    vll a(n);
    a[0] = 1;
    vll left(n, -1);
    for (szt i = 1; i <= n; i++) {
        szt x;
        cin >> x;
        if (i * x < n) a[i * x]--;
        if (szt t = i * (x + 1); t < n) a[t]++;
        for (szt j = 0; j < x; j++) {
            szt r = (j + 1) * i - 1, l = i * j;
            if (l < n) Max(left[min(n - 1, r)], (ll) (i * j));
        }
    }
    vst good;
    for (szt i = 0; i < n; i++) {
        if (i) a[i] += a[i - 1];
        if (a[i] > 0) good.push_back(i);
    }
    
    for (szt i = 1; i < n; i++) Max(left[i], left[i - 1]);

    vst f(n + 1);
    f[0] = 1;
    for (szt i = 0; i < n; i++) {
        if (a[i] > 0) {
            szt l = i ? left[i - 1] : -1;
            (f[i + 1] = f[i] + M - (~l ? f[l] : 0)) %= M;
        }
        (f[i + 1] += f[i]) %= M;
    }
    szt l = left[n - 1];
    return (f[n] + M - (~l ? f[l] : 0)) % M;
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
