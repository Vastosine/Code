#include "../init.cpp"
#include "../init.cpp"

const szt M = 1e9 + 7;

// template<szt M = M>
class Matrix {
  public:
    using ll = long long;
    using vll = vector<ll>;
    Matrix(szt n, szt m) : n(n), m(m), a(n, vll(m)) {}
    Matrix(szt n = 0) : Matrix(n, n) {}
    template<typename V>
    Matrix(const vector<V> &data, bool T = false) : n(data.size() * T + !T), m(data.size() * !T + T), a(n, vll(m)) {
        for (szt i = 0; i < data.size(); i++) {
            (T ? a[i][0] : a[0][i]) = data[i];
        }
    }
    template<typename V>
    Matrix(const vector<vector<V>> &data) : n(data.size()), m(data.empty() ? 0 : data.size()), a(data) {}

    static Matrix identity(szt n) {
        Matrix a(n);
        for (szt i = 0; i < n; i++) a[i][i] = 1;
        return a;
    }

    bool canMulti(const Matrix &matrix) const { return m == matrix.n; }

    Matrix operator*(const Matrix &matrix) const {
        if (!canMulti(matrix)) { assert(false); return {}; }
        Matrix ans(n, matrix.m);
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < matrix.m; j++) {
                __int128 res = 0;
                for (szt k = 0; k < m; k++) {
                    res += a[i][k] * matrix[k][j];
                }
                ans[i][j] = res % M;
            }
        }
        return ans;
    }

    Matrix &operator*=(const Matrix &matrix) { return *this = *this * matrix; };

    Matrix operator^(szt N) const {
        if (n != m) { assert(false); return {}; }
        Matrix cur = *this, res = identity(n);
        while (N) {
            if (N & 1) res *= cur;
            cur *= cur;
            N /= 2;
        }
        return res;
    }

    Matrix operator^(ll N) const {
        return N < 0 ? this->inv() ^ (szt)(-N) : *this ^ (szt)N;
    }

    template<typename T> Matrix &operator^=(const T &N) { return *this = *this ^ N; }

    vll &operator[](szt id) { return a[id]; }
    const vll &operator[](szt id) const { return a[id]; }

    friend istream &operator>>(istream &in, Matrix &data) {
        return in >> data.a;
    }

    friend ostream &operator<<(ostream &out, const Matrix &data) {
        return out << data.a;
    }

    // Extend
    static ll qpow(ll x, ll n) {
        x = (x % M + M) % M;
        ll res = 1;
        while (n) {
            if (n & 1) (res *= x) %= M;
            x = x * x % M;
            n >>= 1;
        }
        return res % M;
    }

    static ll inv(ll x) { return qpow(x, M - 2); }

    Matrix inv() const {

    }

    Matrix transposition() const {
        Matrix res(m, n);
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < m; j++) {
                res[j][i] = a[i][j];
            }
        }
        return res;
    }

    // mode = 0 : A | B
    // mode = 1 : (A^T | B^T)^T
    Matrix merge(const Matrix &p, bool mode = false) const {
        if (mode) {
            assert(m == p.m);
            Matrix res(n + p.n, m);
            for (szt i = 0; i < p.n; i++) {
                res[i + n] = p[i];
            }
            return res;
        }
        assert(n == p.n);
        Matrix res(n, m + p.m);
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < m; j++) res[i][j] = a[i][j];
            for (szt j = 0; j < p.m; j++) res[i][j + m] = a[i][j];
        }
        return res;
    }

    Matrix operator!() const { return transposition(); }

    template<typename T>
    friend vector<T> &operator+=(vector<T> &p, const vector<T> &q) {
        szt len = max(p.size(), q.size());
        p.resize(len);
        for (szt i = 0; i < q.size(); i++) (p[i] += q[i]) %= M;
        return p;
    }

    template<typename T>
    friend vector<T> &operator*=(vector<T> &p, const T &x) {
        for (szt i = 0; i < p.size(); i++) (p[i] *= x) %= M; 
        return p;
    }

    template<typename T>
    friend vector<T> operator*(const vector<T> &p, const T &x) {
        auto tmp = p;
        return p *= x;
    }

    template<typename T>
    friend vector<T> &operator/=(vector<T> &p, const T &x) {
        szt iv = inv(x);
        for (szt i = 0; i < p.size(); i++) (p[i] *= iv) %= M; 
        return p;
    }

    template<typename T>
    friend vector<T> operator/(const vector<T> &p, const T &x) {
        auto tmp = p;
        return p /= x;
    }

    void Gauss() {
        auto findNonZero = [&] (szt col, szt row) {
            while (row < n && !a[row][col]) row++;
            return row;
        };
        for (szt row = 0, col = 0; row < n; row++) {
            szt x;
            while (col < m && (x = findNonZero(col, row)) == n) col++;
            if (col == m) break;
            if (x != row) swap(a[x], a[row]);
            a[row] / a[row][col];
            for (szt i = row + 1; i < n; i++) {

            }
        }
    }
  private:
    szt n, m;
    vector<vll> a;
};