// Problem : $name$ $url$
// Time    : $date$ $time$
#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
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

ll M;


vi lp, primes, mu, phi;
void sieve(szt n) {
    primes.clear(), lp.assign(n + 1, 0), 
    mu.assign(n + 1, 0), phi.assign(n + 1, 0);
    mu[1] = phi[1] = 1;
    for (szt i = 2; i <= n; i++) {
        if (!lp[i]) primes.push_back(i), lp[i] = i, mu[i] = -1, phi[i] = i - 1;
        for (int p : primes) {
            if (p > lp[i] || i * p > n) break;
            lp[i * p] = p;
            if (p == lp[i]) {
                mu[i * p] = 0;
                phi[i * p] = phi[i] * p;
            } else {
                mu[i * p] = -mu[i];
                phi[i * p] = phi[i] * (p - 1);
            }
        }
    }
}

ll eFunction(ll x) { return x == 1; }
ll cFunction(ll) { return 1; }
ll idFunction(ll x) { return x; }

template<typename F, typename FM, typename G, typename H>
ll Du(szt n, const vector<F> &sf, FM &&fm, G &&sg, H &&sh) {
    if (n < sf.size()) return sf[n];
    if (auto it = fm.find(n); it != fm.end()) return it->second;
    ll res = sh(n);
    for (szt l = 1, r = 1; l < n; l = r) {
        szt x = n / (l + 1);
        r = n / x;
        (res -= (ll) (sg(r) - sg(l)) * Du(x, sf, fm, sg, sh) % M) %= M;
    }
    res = (res % M + M) % M;
    fm[n] = res;
    return res;
}

ll qpow(ll x, ll n, ll m = M) {
    x = (x % m + m) % m;
    __int128 res = 1;
    while (n) {
        if (n & 1) (res *= x) %= m;
        x = (__int128) x * x % m;
        n >>= 1;
    }
    return res % m;
}

// m need to be prime
ll inv(ll x, ll m = M) {
    return qpow(x, m - 2, m);
}

auto getMu(szt n) {
    static vi Mu;
    if (Mu.empty()) {
        Mu = mu;
        for (szt i = 1; i < Mu.size(); i++) Mu[i] += Mu[i - 1];
    }
    static unordered_map<ll, ll> MMap;
    return Du(n, Mu, MMap, idFunction, cFunction);
}

template<typename F>
ll sqrtDecomposition(szt n, F &&f, szt st = 1, bool up = false) {
    ll res = 0;
    for (szt l = st - 1, r; l + up < n; l = r) {
        ll x = (n - up) / (l + 1) + up;
        r = (n - up) / (x - up);
        (res += (getMu(r) - getMu(l)) * (__int128) f(x) % M) %= M;
    }
    return (res % M + M) % M;
}

auto Main(int = 0) {
    szt n;
    cin >> n >> M;
    sieve(1e7);
    return (M + 1 - sqrtDecomposition(n, [&] (ll x) { return (__int128) x * inv(n - x) % M; }, 2)) % M;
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
