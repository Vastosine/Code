// Problem : E. The Child and Binary Tree https://codeforces.com/problemset/problem/438/E
// Time    : 2026-12-26 08:20:40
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
    Poly(const initializer_list<ll> &lst) : a(lst) {}
    Poly(szt n = 0, ll val = 0) : a(n, val) {}

    Poly Inv() const { return Inv(a.size()); }
    Poly Inv(szt len) const {
        szt n = a.size();
        if (!n) return {};
        assert(a[0]);
        vll g = {inv(a[0])}, tmp;
        for (szt m = 1; m < len; ) {
            Min(m <<= 1, len);
            tmp = NTT({a.begin(), a.begin() + min(m, n)}, g);
            tmp.resize(m);
            for (auto &x : tmp) x = (M - x) % M;
            tmp[0] = (tmp[0] + 2) % M;
            g = NTT(tmp, g);
            g.resize(m);
        }
        g.resize(len);
        return g;
    }

    Poly Qpow(ll n, szt len) const {
        Poly cur = *this, res{1};
        if (n < 0) n = -n, cur = cur.Inv(len);
        while (n) {
            if (n & 1) {
                res *= cur;
                if (res.size() > len) res.resize(len);
            }
            cur *= cur;
            n /= 2;
            if (cur.size() > len) cur.resize(len);
        }
        return res;
    }

    // cut
    Poly Qpow(ll n) const { return Qpow(n, a.size()); }
    // not cut
    Poly fullQpow(ll n) const { assert(n >= 0); return Qpow(n, INF); }

    // n >= 0 : not cut
    // n < 0 : cut
    Poly operator^(ll n) const {
        if (n < 0) return Qpow(n);
        else return fullQpow(n);
    }

    Poly operator+(const Poly &p) const { Poly tmp = *this; return tmp += p; }
    Poly &operator+=(const Poly &p) {
        if (p.size() > a.size()) a.resize(p.size());
        for (szt i = 0; i < p.size(); i++) fix(a[i] += p[i]);
        return *this;
    }

    Poly operator-(const Poly &p) const { Poly tmp = *this; return tmp -= p; }
    Poly &operator-=(const Poly &p) {
        if (p.size() > a.size()) a.resize(p.size());
        for (szt i = 0; i < p.size(); i++) fix(a[i] -= p[i]);
        return *this;
    }
    Poly operator*(const Poly &p) const { return NTT(this->a, p.a); }
    Poly &operator*=(const Poly &p) { return *this = NTT(this->a, p.a); }
    Poly &operator^=(ll n) { return *this = *this ^ n; }
    pair<Poly, Poly> operator/(const Poly &p) const {
        Poly f = *this, g = p;
        g.clean();
        szt n = a.size(), m = g.size(), k = n - m + 1;
        f.reverse();
        f.resize(k);
        g.reverse();
        Poly q = f * g.Inv(k);
        q.resize(k);
        q.reverse();
        Poly r = *this - p * q;
        r.resize(m - 1);
        return {q, r};
    }
    Poly &operator/=(const Poly &p) { return *this = (*this / p).first; }
    Poly &operator%=(const Poly &p) { return *this = (*this / p).second; }
    Poly operator*(ll x) const { Poly tmp = *this; return tmp *= x; }
    Poly &operator*=(ll x) {
        fix(x);
        for (auto &i : a) i = (i * x) % M;
        return *this;
    }
    Poly operator/(ll x) const { return *this * inv(x); }
    Poly &operator/=(ll x) { return *this *= inv(x); }

    szt size() const { return a.size(); }
    ll &operator[](szt x) { return a[x]; }
    const ll &operator[](szt x) const { return a[x]; }

    auto begin() { return a.begin(); }
    auto end() { return a.end(); }

    friend istream &operator>>(istream &in, Poly &data) {
        return in >> data.a;
    }

    friend ostream &operator<<(ostream &out, const Poly &data) {
        return out << data.a;
    }

    Poly &reverse() { return Reverse(a), *this;}
    Poly &resize(szt n) { return a.resize(n), *this;}

    // df/dx
    Poly operator*() const {
        if (a.empty()) return {};
        Poly res(a.size() - 1);
        for (szt i = 1; i < a.size(); i++) {
            res[i - 1] = a[i] * i % M;
        }
        res.clean();
        return res;
    }

    // integral f * dx
    Poly operator!() const {
        Poly res(a.size() + 1);
        for (szt i = 1; i <= a.size(); i++) {
            res[i] = a[i - 1] * inv(i) % M;
        }
        res.clean();
        return res;
    }

    Poly ln() const {
        assert(a[0] == 1);
        return (!(**this * this->Inv()).resize(a.size())).resize(a.size());
    }

    Poly exp() const {
        assert(!a[0]);
        Poly g{1}, tmp;
        szt n = a.size();
        for (szt m = 1; m < n; ) {
            Min(m <<= 1, n);
            g.resize(m);
            (tmp = *this).resize(m)[0]++;
            g = g * (tmp - g.ln());
            g.resize(m);
        }
        return g.resize(n);
    }

    Poly sqrt() const {
        assert(a[0] == 1);
        Poly g{1};
        szt n = a.size();
        for (szt m = 1; m < n; ) {
            Min(m <<= 1, n);
            g.resize(m);
            g = (g + (Poly(*this).resize(m) * g.Inv()).resize(m)) / 2;
        }
        return g.resize(n);
    }

    friend Poly ln(const Poly &p) { return p.ln(); }
    friend Poly exp(const Poly &p) { return p.exp(); }
    friend Poly sqrt(const Poly &p) { return p.sqrt(); }

    bool operator==(const Poly &p) const = default;

  private:
    static ll &fix(ll &x) { return x = (x % M + M) % M; }
    void clean() { while (!a.empty() && !a.back()) a.pop_back(); }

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
    Poly g(m + 1);
    while (n--) {
        szt x;
        cin >> x;
        if (x <= m) g[x] = 1;
    }
    Poly f{1};
    m++;
    for (szt k = 1; k < m; ) {
        k *= 2;
        f = ((f.resize(k).Qpow(2) * g).resize(k) - Poly{1}) * ((f * g).resize(k) * 2 - Poly{1}).Inv(k);
        f.resize(k);
    }
    f.resize(m);
    for (szt i = 1; i < m; i++) cout << f[i] << "\n";
    return 0;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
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
