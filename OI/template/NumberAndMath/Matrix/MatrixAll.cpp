#include "../../init.cpp"
#include <vector>

template<typename T, typename VT = vector<T>>
class MatrixBase {
  public:
    MatrixBase(szt n, szt m) : n(n), m(m), a(n, VTInit(m)) {}
    MatrixBase(szt n = 0) : n(n), m(n), a(n, VTInit(m)) {}
    template<typename V>
    MatrixBase(const vector<vector<V>> &data) {
        n = data.size(), m = 0;
        for (szt i = 0; i < n; i++) Max(m, data[i].size());
        a.assign(n, VTInit(m));
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < data[i].size(); j++) {
                a[i][j] = transform(data[i][j]);
            }
        }
    }
    template<typename V>
    MatrixBase(const vector<V> &data) : MatrixBase(1, data.size()) {
        for (szt i = 0; i < m; i++) a[0][i] = transform(data[i]);
    }

    MatrixBase operator!() const {
        MatrixBase res(m, n);
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < m; j++) {
                res[j][i] = a[i][j];
            }
        }
        return res;
    }

    VT &operator[](szt x) { return a[x]; }
    const VT &operator[](szt x) const { return a[x]; }

    friend istream &operator>>(istream &in, MatrixBase &p) {
        T x;
        for (szt i = 0; i < p.n; i++) {
            for (szt j = 0; j < p.m; j++) {
                in >> x;
                p[i][j] = p.transform(x);
            }
        }
        return in;
    }

    friend ostream &operator<<(ostream &out, const MatrixBase &p) {
        for (szt i = 0; i < p.n; i++) {
            for (szt j = 0; j < p.m; j++) {
                out << p[i][j];
                if (j < p.m - 1) cout << " ";
            }
            if (i < p.n - 1) cout << "\n";
        }
        return out;
    }

    static MatrixBase identity(szt n) {
        MatrixBase res(n);
        for (szt i = 0; i < n; i++) res[i][i] = 1;
        return res;
    }

    MatrixBase operator^(ll N) const {
        assert(n == m);
        MatrixBase cur = *this, res = identity(n);
        // if (n < 0) n = -n, cur = cur.inv();
        while (N) {
            if (N & 1) res *= cur;
            cur *= cur;
            N /= 2;
        }
        return res;
    } 
    
    MatrixBase &operator^=(ll N) { return *this = *this ^ N; }

    MatrixBase operator*(const MatrixBase &p) const {
        assert(m == p.n);
        MatrixBase res(n, p.m);
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < p.m; j++) {
                for (szt k = 0; k < m; k++) {
                    addTo(res[i][j], mul(a[i][k], p[k][j]));
                }
            }
        }
        return res;
    }

    MatrixBase &operator*=(const MatrixBase &p) { return *this = *this * p; }
    
  protected:
    virtual VT VTInit(szt len) const { return VT(len); }

    virtual T &transformTo(T &x) const { return x; }
    virtual T &oppTo(T &x) const { return x = -x; }
    virtual T &addTo(T &x, const T &y) const { return transformTo(x += y); }
    virtual T &mulTo(T &x, const T &y) const { return transformTo(x *= y); }
    T transform(const T &x) const { T tmp = x; return transformTo(tmp); }
    T opp(const T &x) const { T tmp = x; return oppTo(x); }
    T add(const T &x, const T &y) const { T tmp = x; return addTo(tmp, y); }
    T mul(const T &x, const T &y) const { T tmp = x; return mulTo(tmp, y); }

    szt n, m;
    vector<VT> a;
};

template<szt M = 1000000007>
class Matrix : public MatrixBase<ll> {
  public:
    Matrix(szt n = 0) : MatrixBase(n) {}
    Matrix(szt n, szt m) : MatrixBase(n, m) {}
    template<typename V> Matrix(const vector<V> &data) : MatrixBase(data) {}

  protected:
    ll &transformTo(ll &x) const override { return x = (x + M) % M; }
    ll &oppTo(ll &x) const override { return x = (M - x % M) % M; }
};

int main() {
    szt n, m;
    cin >> n >> m;
    Matrix a(n);
    cin >> a;
    cout << (a ^= m);
    // auto [has, res] = a.inv();
    // // assert(res * a == Matrix::identity(n));
    // if (has) cout << res;
    // else cout << "No Solution";
}