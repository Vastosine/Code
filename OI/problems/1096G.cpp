// Problem : G. Lucky Tickets https://codeforces.com/problemset/problem/1096/G
// Time    : 2026-12-25 18:21:18
#include <algorithm>
#include <cassert>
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

const ll M = 998244353, G = 3;

template<typename T = ll>
class NTT {
  public:
    static T qpow(T x, szt n) {
        x = (x % M + M) % M;
        T res = 1;
        while (n) {
            if (n & 1) (res *= x) %= M;
            x = x * x % M;
            n >>= 1;
        }
        return res % M;
    }

    static void getBitReverse(vst &rev, szt k) {
        szt n = 1ull << k;
        rev.assign(n, 0);
        for (szt i = 1; i < n; i++) {
            rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
        }
    }

    static void DFT(vector<T> &a, const vst &rev, szt k, int mode = 1) {
        szt n = 1ull << k;
        for (szt i = 0; i < n; i++) if (i < rev[i]) swap(a[i], a[rev[i]]);
        for (szt d = 1; d <= k; d++) {
            szt len = 1ull << (d - 1);
            T w = qpow(G, (M - 1) / (len << 1));
            if (mode == -1) w = qpow(w, M - 2);
            for (szt i = 0; i < n; i += len << 1) {
                T cur = 1;
                for (szt j = 0; j < len; j++, (cur *= w) %= M) {
                    T u = a[i + j], v = a[i + j + len] * cur % M;
                    a[i + j] = (u + v) % M;
                    a[i + j + len] = (u + M - v) % M;
                }
            }
        }
        if (mode == -1) {
            T inv = qpow(n, M - 2);
            for (auto &i : a) (i *= inv) %= M;
        }
    }

    NTT(const vector<T> &A, const vector<T> &B) : n(A.size()), m(B.size()), s((A.empty() || B.empty()) ? 0 : n + m - 1) {
        if (!s) return ;
        k = 0, N = 1;
        while (N < s) k++, N <<= 1;
        assert((M - 1) % N == 0);
        assign(N, a, b);
        for (szt i = 0; i < n; i++) a[i] = (A[i] % M + M) % M;
        for (szt i = 0; i < m; i++) b[i] = (B[i] % M + M) % M;
        getBitReverse(rev, k);
        DFT(a, rev, k);
        DFT(b, rev, k);
        c.assign(N, 0);
        for (szt i = 0; i < N; i++) {
            c[i] = (a[i] * b[i]) % M;
        }
        DFT(c, rev, k, -1);
        c.resize(s);
    }

    operator vector<T>() const { return c; }
  private:
    szt n, m, s, N, k;
    vector<T> a, b, c;
    vst rev;
};

class Poly {
  public:
    template<typename V>
    Poly(const vector<V> &data) : a(data) {}
    Poly(const NTT<ll> &data) : a((vll) data) {}
    template<typename V>
    Poly(const V &val) : a(1, val) {}
    Poly() = default;
    template<typename V> Poly(szt n, const V &val) : a(n, val) {}

    Poly operator*(const Poly &p) const { return NTT(this->a, p.a); }
    Poly &operator*=(const Poly &p) { return *this = NTT(this->a, p.a); }

    Poly inv() const {
        szt n = a.size();
        if (!n) return {};
        assert(a[0]);
        vll g = {inv(a[0])}, tmp;
        for (szt m = 1; m < n; ) {
            Min(m <<= 1, n);
            tmp = NTT({a.begin(), a.begin() + m}, g);
            tmp.resize(m);
            for (auto &x : tmp) x = (M - x) % M;
            tmp[0] = (tmp[0] + 2) % M;
            g = NTT(tmp, g);
            g.resize(m);
        }
        g.resize(n);
        return g;
    }

    Poly operator^(ll n) const {
        Poly cur = *this, res = 1;
        if (n < 0) n = -n, cur = cur.inv();
        while (n) {
            if (n & 1) res *= cur;
            cur *= cur;
            n /= 2;
        }
        return res;
    }

    Poly &operator^=(ll n) { return *this = *this ^ n; }

    szt size() { return a.size(); }
    ll &operator[](szt x) { return a[x]; }
    const ll &operator[](szt x) const { return a[x]; }

    auto begin() { return a.begin(); }
    auto end() { return a.end(); }

  private:
    static ll qpow(ll x, ll n, ll m = M) {
        x = (x % m + m) % m;
        ll res = 1;
        while (n) {
            if (n & 1) (res *= x) %= m;
            x = x * x % m;
            n >>= 1;
        }
        return res % m;
    }

    static ll inv(ll x, ll m = M) {
        return qpow(x, m - 2, m);
    }

    vll a;
};

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    Poly a(10, 0);
    while (m--) {
        szt x;
        cin >> x;
        a[x] = 1;
    }
    szt res = 0;
    a ^= (n >> 1);
    for (auto &i : a) (res += i * i) %= M;
    return res;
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
