// Problem : P4723 【模板】常系数齐次线性递推 https://www.luogu.com.cn/problem/P4723
// Time    : 2026-12-30 14:43:55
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

class NTT {
  public:
    static ll qpow(ll x, szt n) {
        x = (x % M + M) % M;
        ll res = 1;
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

    static void DFT(vector<ll> &a, const vst &rev, szt k, int mode = 1) {
        szt n = 1ull << k;
        for (szt i = 0; i < n; i++) if (i < rev[i]) swap(a[i], a[rev[i]]);
        for (szt d = 1; d <= k; d++) {
            szt len = 1ull << (d - 1);
            ll w = qpow(G, (M - 1) / (len << 1));
            if (mode == -1) w = qpow(w, M - 2);
            for (szt i = 0; i < n; i += len << 1) {
                ll cur = 1;
                for (szt j = 0; j < len; j++, (cur *= w) %= M) {
                    ll u = a[i + j], v = a[i + j + len] * cur % M;
                    a[i + j] = (u + v) % M;
                    a[i + j + len] = (u + M - v) % M;
                }
            }
        }
        if (mode == -1) {
            ll inv = qpow(n, M - 2);
            for (auto &i : a) (i *= inv) %= M;
        }
    }

    template<typename V>
    NTT(const vector<V> &A, const vector<V> &B) : n(A.size()), m(B.size()), s((A.empty() || B.empty()) ? 0 : n + m - 1) {
        if (!s) return ;

        if (min(n, m) < 60) {
            a.resize(n), b.resize(m), c.resize(s);
            for (szt i = 0; i < n; i++) a[i] = (A[i] % M + M) % M;
            for (szt i = 0; i < m; i++) b[i] = (B[i] % M + M) % M;
            for (szt i = 0; i < n; i++) {
                for (szt j = 0; j < m; j++) {
                    (c[i + j] += a[i] * b[j] % M) %= M;
                }
            }
            return;
        }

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

    operator vector<ll>() const { return c; }
  private:
    szt n, m, s, N, k;
    vector<ll> a, b, c;
    vst rev;
};


class Poly {
  public:
    template<typename V>
    Poly(const vector<V> &data) : a(data) { Fix(); }
    Poly(const NTT &data) : a((vll) data) {}
    Poly(const initializer_list<ll> &lst) : a(lst) { Fix(); }
    Poly(szt n = 0, ll val = 0) : a(n, fix(val)) {}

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

    Poly Qpow(const string &s) const {
        szt n = 0, m = 0, k = 0, N = a.size();
        for (int c : s) {
            n = (n * 10 + c - '0') % M;
            k = (k * 10 + c - '0') % (M - 1);
            m = min(N, max(m, m * 10 + c - '0'));
        }
        if (!m) return Poly{1}.resize(N);
        szt len = 0;
        while (len < N && !a[len]) len++;
        szt pos = len * m;
        if (pos >= N) return Poly(N);
        Poly p(N - len * m);
        ll C = a[len], iC = inv(C);
        for (szt i = 0; i < p.size(); i++) {
            p[i] = a[i + len] * iC % M;
        }
        p = p.Qpow(n).resize(p.size());
        Poly res(N);
        for (szt i = pos; i < N; i++) res[i] = p[i - pos];
        return res * qpow(C, k);
    }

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
        if (m > n) return {{}, *this};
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

    // extend extend
    template<typename T>
    vll calculate(const vector<T> &X) { return MultiTree(X).calculate(*this); }

    template<typename T>
    Poly(const vector<T> &X, const vector<T> &Y) : Poly(MultiTree(X).insert(Y)) {}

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

  private:
    static ll &fix(ll &x) { return x = (x % M + M) % M; }
    void clean() { while (!a.empty() && !a.back()) a.pop_back(); }

    void Fix() { for (auto &x : a) fix(x); }

    struct MultiTree {
        template<typename T>
        MultiTree(const vector<T> &X) { build(X); }

        void init(szt N) {
            n = N;
            assign(n << 2, p, l, r);
            l[1] = 0, r[1] = N - 1;
            o = {1};
        }

        void add(szt u, szt L, szt R) {
            o.push_back(u);
            l[u] = L, r[u] = R;
        }

        template<typename T>
        void build(const vector<T> &X) {
            init(X.size());
            for (szt i = 0; i < o.size(); i++) {
                szt u = o[i];
                if (l[u] == r[u]) continue;
                szt mid = (l[u] + r[u]) >> 1;
                add(ls(u), l[u], mid);
                add(rs(u), mid + 1, r[u]);
            }
            for (szt i = o.size() - 1; ~i; i--) {
                szt u = o[i];
                if (l[u] == r[u]) p[u] = {(M - X[l[u]] % M) % M, 1};
                else p[u] = p[ls(u)] * p[rs(u)];
            }
        }

        szt ls(szt u) { return u << 1; }
        szt rs(szt u) { return (u << 1) | 1; }

        vll calculate(const Poly &P) const {
            vector<Poly> q(n << 2);
            vll res(n);
            for (szt u : o) {
                q[u] = ((u == 1 ? P : q[u >> 1]) / p[u]).second;
                if (l[u] == r[u]) res[l[u]] = q[u][0];
            }
            return res;
        }

        template<typename T>
        Poly insert(const vector<T> &Y) {
            if (!n) return {};
            vll Z = calculate(*p[1]);
            vll w(n);
            vector<Poly> res(n << 2);
            for (szt i = 0; i < n; i++) {
                w[i] = (Y[i] % M + M) % M * inv(Z[i]) % M;
            }
            for (szt i = o.size() - 1; ~i; i--) {
                szt u = o[i];
                if (l[u] == r[u]) res[u] = {w[l[u]]};
                else res[u] = res[ls(u)] * p[rs(u)] + res[rs(u)] * p[ls(u)];
            }
            return res[1];
        }

        szt n;
        vector<Poly> p;
        vst o, l, r;
    };
    

    vll a;
};

ll BostanMori(Poly P, Poly Q, szt n) {
    assert(Q.size() && Q[0]);
    if (!P.size()) return 0;
    while (n) {
        Poly negQ = Q;
        for (szt i = 1; i < Q.size(); i += 2) negQ[i] = (M - negQ[i]) % M;

        Poly S = P * negQ, T = Q * negQ;
        vll np, nq;
        for (szt i = (n & 1); i < S.size(); i += 2) np.push_back(S[i]);
        for (szt i = 0; i < T.size(); i += 2) nq.push_back(T[i]);
        P = np, Q = nq;
        n >>= 1;
        if (!P.size()) return 0;
    }
    return P[0] * Poly::inv(Q[0]) % M;
}

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vll a(m), c(m);
    cin >> c >> a;
    Poly Q(m + 1), P(m), T = Poly(a) * Poly(c);
    Q[0] = 1;
    for (szt i = 0; i < m; i++) Q[i + 1] = (M - c[i] % M) % M;
    P[0] = a[0];
    for (szt i = 1; i < m; i++) P[i] = a[i] - T[i - 1];
    return BostanMori(P, Q, n);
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
