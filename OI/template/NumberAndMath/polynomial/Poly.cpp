#include "NTT.cpp"

class Poly {
  public:
    template<typename V>
    Poly(const vector<V> &data) : a(data) {}
    Poly(const NTT<ll> &data) : a((vll) data) {}
    template<typename V> Poly(const V &val) : a(1, val) {}
    template<typename V> Poly(szt n, const V &val) : a(n, val) {}
    Poly() = default;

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
