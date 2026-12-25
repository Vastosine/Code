#include "NTT.cpp"

class Poly {
  public:
    template<typename V>
    Poly(const vector<V> &data) : a(data) {}
    Poly(const NTT<ll> &data) : a((vll) data) {}
    Poly(const initializer_list<ll> &lst) : a(lst) {}
    Poly(szt n, ll val = 0) : a(n, val) {}
    Poly() = default;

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

    Poly operator^(ll n) const {
        Poly cur = *this, res{1};
        if (n < 0) n = -n, cur = cur.Inv();
        while (n) {
            if (n & 1) res *= cur;
            cur *= cur;
            n /= 2;
        }
        return res;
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
        szt n = a.size(), m = p.size(), k = n - m + 1;
        Poly f = *this, g = p;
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

    void reverse() { Reverse(a);}
    void resize(szt n) { a.resize(n);}

  private:
    static ll &fix(ll &x) { return x = (x % M + M) % M; }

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

int main() {
    szt n, m;
    cin >> n >> m;
    n++;
    m++;
    Poly a(n), b(m);
    cin >> a >> b;
    auto [q, r] = a / b;
    cout << q << "\n" << r;
}
