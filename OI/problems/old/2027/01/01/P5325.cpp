// Problem : P5325 【模板】Min_25 筛 https://www.luogu.com.cn/problem/P5325
// Time    : 2027-01-01 21:00:57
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
template<typename T> void Unique(T &&a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename T> void Reverse(T &&a) { reverse(a.begin(), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}

const ll M = 1e9 + 7;

vst lp, primes;
void sieve(szt n) {
    assign(n + 1, lp);
    primes.clear();
    for (szt i = 2; i <= n; i++) {
        if (!lp[i]) {
            primes.push_back(i), lp[i] = i;
        }
        for (int p : primes) {
            if (p > lp[i] || i * p > n) break;
            lp[i * p] = p;
        }
    }
}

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

const ll INV2 = inv(2), INV6 = inv(6); 

szt f(szt x) { return x % M * ((x - 1) % M) % M; }

auto Main(int = 0) {
    szt n;
    cin >> n;
    szt s = sqrt((long double)n);
    while ((s + 1) * (s + 1) <= n) ++s;
    while (s * s > n) --s;
    sieve(s);
    vst g1, g2, id1, id2, sp1, sp2, X;
    assign(s + 1, id1, id2, sp1, sp2);
    for (szt i = 2; i <= s; i++) {
        if (lp[i] == i) sp2[i] = i * (sp1[i] = i) % M;
        (sp1[i] += sp1[i - 1]) %= M, (sp2[i] += sp2[i - 1]) %= M;
    }
    for (szt l = 0, r = 0; l < n; l = r) {
        szt x = n / (l + 1);
        r = n / x;
        (x <= s ? id1[x] : id2[n / x]) = g1.size();
        X.push_back(x);
        x %= M;
        g1.push_back((x * (x + 1) / 2 + M - 1) % M);
        g2.push_back((x * (x + 1) % M * (2 * x % M + 1) % M * INV6 + M - 1) % M);
    }
    auto getID = [&] (szt x) {
        return x <= s ? id1[x] : id2[n / x];
    };
    for (szt p : primes) {
        for (szt i = 0; i < g1.size() && X[i] >= p * p; i++) {
            szt id = getID(X[i] / p);
            (g1[i] += M - p * (g1[id] - sp1[p - 1] + M) % M) %= M;
            (g2[i] += M - p * p % M * (g2[id] - sp2[p - 1] + M) % M) %= M;
        }
    }
    // cerr << g1 << "\n";
    // cerr << g2 << "\n";

    auto calc = [&] (auto &&calc, szt x, szt y) -> szt {
        if (y && primes[y - 1] >= x) return 0;
        szt id = getID(x);
        szt ans = (g2[id] + M + (y ? M + sp1[primes[y - 1]] - sp2[primes[y - 1]] : 0) - g1[id]) % M;
        for (szt i = y + 1; i <= primes.size(); i++) {
            szt p = primes[i - 1];
            if (p * p > x) break;
            for (szt c = 1, cur = p; cur <= x; cur *= p, c++) {
                (ans += f(cur) * (calc(calc, x / cur, i) + (c > 1))) %= M;
            }
        }
        return ans;
    };
    return (calc(calc, n, 0) + 1) % M;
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
