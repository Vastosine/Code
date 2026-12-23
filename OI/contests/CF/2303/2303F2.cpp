// Problem : F2. Second Derivative (Arbitrary Array) https://codeforces.com/contest/2303/problem/F2
// Time    : 2026-12-22 22:38:01
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std; typedef __int128 ll; typedef vector<bool> vb; typedef vector<int> vi; typedef vector<ll> vll; typedef pair<int, int> pii; typedef pair<ll, ll> pll;
typedef unsigned long long szt; typedef vector<szt> vst; typedef pair<szt, szt> pst;

istream &operator>>(istream &in, __int128 &a) {
    long long x;
    in >> x;
    a = x;
    return in;
}

ostream &operator<<(ostream &out, __int128 a) {
    return out << (long long) a;
}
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


vll Main(int = 0) {
    ll n;
    cin >> n;
    vll a(n), b(n - 2);
    cin >> a >> b;
    Sort(a);
    vll B = b;
    for (szt i = 1; i < B.size(); i++) B[i] += B[i - 1];
    for (szt i = 1; i < B.size(); i++) B[i] += B[i - 1];

    auto get = [&] (ll x, ll y) {
        vll p(n);
        p[0] = y;
        p[1] = y + x;
        for (ll i = 2; i < n; i++) p[i] = y + x * i + B[i - 2];
        return p;
    };
    auto check = [&] (ll x, ll y) {
        vll p = get(x, y);
        Sort(p);
        return p == a;
    };
    ll sb = 0, sa = 0;
    for (ll i : a) sa += i;
    for (ll i : B) sb += i;
    if ((sa - sb) * 2 % n) return {-1};
    vll A = a;
    Unique(A);
    ll s = (sa - sb) * 2 / n;
    for (auto y : A) {
        if ((s - 2 * y) % (n - 1)) continue;
        ll x = (s - 2 * y) / (n - 1);
        if (check(x, y)) return get(x, y);
    }
    return {-1};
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
