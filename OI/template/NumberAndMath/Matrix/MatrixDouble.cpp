#include "../../init.cpp"

using vt = double;
using vd = vector<vt>;

class Matrix {
  public:
    Matrix(szt n, szt m) : n(n), m(m), a(n, vd(m)) {}
    Matrix(szt n = 0) : Matrix(n, n) {}
    template<typename V>
    Matrix(const vector<V> &data, bool T = false) : n(data.size() * T + !T), m(data.size() * !T + T), a(n, vd(m)) {
        for (szt i = 0; i < data.size(); i++) {
            (T ? a[i][0] : a[0][i]) = data[i];
        }
    }
    template<typename V>
    Matrix(const vector<vector<V>> &data) : n(data.size()), m(data.empty() ? 0 : data[0].size()), a(data) {}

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
                ans[i][j] = res;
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
        return N < 0 ? this->inv().second ^ (szt)(-N) : *this ^ (szt)N;
    }

    template<typename T> Matrix &operator^=(const T &N) { return *this = *this ^ N; }

    vd &operator[](szt id) { return a[id]; }
    const vd &operator[](szt id) const { return a[id]; }

    friend istream &operator>>(istream &in, Matrix &data) {
        return in >> data.a;
    }

    friend ostream &operator<<(ostream &out, const Matrix &data) {
        return out << data.a;
    }

    // Extend
    static vt qpow(vt x, szt n) {
        vt res = 1;
        while (n) {
            if (n & 1) res *= x;
            x = x * x;
            n >>= 1;
        }
        return res;
    }

    pair<bool, Matrix> inv() const {
        assert(n == m);
        Matrix res = merge(identity(n));
        auto [r, c] = res.Gauss();
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < n; j++) {
                res[i][j] = res[i][j + n];
            }
            res[i].resize(n);
        }
        res.m = n;
        return {r == n && c == n, res};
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
    Matrix merge(const Matrix &p, bool mode = false) const {\
        Matrix res = *this;
        return res.mergeSelf(p, mode);
    }

    Matrix &mergeSelf(const Matrix &p, bool mode = false) {
        if (mode) {
            assert(m == p.m);
            a.resize(n + p.n);
            for (szt i = 0; i < p.n; i++) {
                a[i + n] = p[i];
            }
            n += p.n;
            return *this;
        }
        assert(n == p.n);
        for (szt i = 0; i < n; i++) {
            a[i].resize(m + p.m);
            for (szt j = 0; j < p.m; j++) a[i][j + m] = p[i][j];
        }
        m += p.m;
        return *this;
    }

    Matrix operator!() const { return transposition(); }

    pst Gauss() {
        auto findNonZero = [&] (szt col, szt row) {
            while (row < n && !a[row][col]) row++;
            return row;
        };
        auto mul = [&] (szt row, vt x) {
            for (szt i = 0; i < m; i++) (a[row][i] *= x);
        };
        auto add = [&] (szt row, szt ar, vt scale = 1) {
            for (szt i = 0; i < m; i++) (a[row][i] += a[ar][i] * scale);
        };
        szt row, col;
        for (row = 0, col = 0; row < n; row++, col++) {
            szt x;
            while (col < m && (x = findNonZero(col, row)) == n) col++;
            if (col == m) break;
            if (x != row) swap(a[x], a[row]);
            mul(row, 1 / a[row][col]);
            for (szt i = 0; i < n; i++) {
                if (i != row && a[i][col]) add(i, row, -a[i][col]);
            }
        }
        return {row, col};
    }

    bool operator<=>(const Matrix &p) const = default;
  private:
    szt n, m;
    vector<vd> a;
};

bool isZero(double x) { return abs(x) < 1e-5; }

int main() {
    szt n;
    cin >> n;
    Matrix a(n, n + 1);
    cin >> a;
    auto [r, c] = a.Gauss();
    // assert(res * a == Matrix::identity(n));
    if (r == n && c == n) {
        for (szt i = 0; i < n; i++) {
            cout << "x" << i + 1 << "=" << a[i][n] << "\n";
        }
    } else {
        for (szt i = 0; i < n; i++) {
            bool p = 1;
            for (szt j = 0; j < n; j++) {
                if (!isZero(a[i][j])) p = 0;
            }
            if (!isZero(a[i][n]) && p) {
                cout << "-1\n";
                return 0;
            }
        }
        cout << "0\n";
    }
}