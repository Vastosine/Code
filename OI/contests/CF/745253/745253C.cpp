// Problem : C. Bracket Insertion https://codeforces.com/gym/745253/problem/C
// Time    : 2026-12-30 20:57:17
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

const ll M = (1 << 23) * 7 * 17 + 1;
// const ll M = 1e9 + 7;

ll qpow(ll x, ll n, ll m = M) {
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
ll inv(ll x, ll m = M) {
    return qpow(x, m - 2, m);
}

auto Main(int = 0) {
    szt n, q;
    cin >> n >> q;
    szt p = inv(10000) * q % M;
    vector<vst> f(n + 1, vst(n * 2 + 5));
    f[0][0] = 1;
    vst X = {(M + 1 - p) % M, p};
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < i * 2 + 1; j++) {
            szt t = j * inv(2 * i + 1) % M;
            vst Y = {(M + 1 - t) % M, t};
            for (int x : {0, 1}) {
                for (int y : {0, 1}) {
                    if (!x && !y) continue;
                    int d = x * 2 - 1 + y;
                    if ((int) j + d >= 0) (f[i + 1][j + d] += f[i][j] * X[x] % M * Y[y] % M) %= M;
                }
            }
        }
    }
    cerr << f << "\n";
    szt ans = 0;
    for (auto &i : f[n]) {
        (ans += i) %= M;
    }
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
