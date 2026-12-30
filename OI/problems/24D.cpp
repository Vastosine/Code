// Problem : D. Broken robot https://codeforces.com/problemset/problem/24/D
// Time    : 2026-12-30 10:52:04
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
                vt res = 0;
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
            for (szt i = 0; i < 2 && i + row < n; i++) (a[row][i + row] *= x);
            a[row][n] *= x;
        };
        auto add = [&] (szt row, szt ar, vt scale = 1) {
            for (szt i = 0; i < 2 && i + ar < n; i++) (a[row][i + ar] += a[ar][i + ar] * scale);
            a[row][n] += a[ar][n] * scale;
        };
        szt row, col;
        for (row = 0, col = 0; row < n; row++, col++) {
            szt x;
            while (col < m && (x = findNonZero(col, row)) == n) col++;
            if (col == m) break;
            if (x != row) swap(a[x], a[row]);
            mul(row, 1 / a[row][col]);
            if (row + 1 < n) add(row + 1, row, -a[row + 1][col]);
            // for (szt i = row + 1; i < n; i++) {
            //     if (i != row && a[i][col]) 
            // }
        }
        for (szt i = n - 1; i; i--) {
            a[i - 1][n] -= a[i - 1][i] * a[i][n];
            a[i - 1][i] = 0;
        }
        return {row, col};
    }

    bool operator<=>(const Matrix &p) const = default;
  private:
    szt n, m;
    vector<vd> a;
};

double Main(int = 0) {
    szt n, m, x, y;
    cin >> n >> m >> x >> y;
    Matrix a(m, m + 1);
    if (m == 1) return (n - x) * 2;
    vd g(m);
    auto apply = [&] () {
        a[0][0] = a[m - 1][m - 1] = -2.0 / 3, a[0][1] = a[m - 1][m - 2] = 1.0 / 3;
        a[0][m] = 1 - g[0] / 3, a[m - 1][m] = 1 - g[m - 1] / 3;
        for (szt i = 1; i < m - 1; i++) {
            a[i][i] = -3.0 / 4;
            a[i][i - 1] = a[i][i + 1] = 1.0 / 4;
            a[i][m] = 1 - g[i] / 4;
        }
    };
    while (x++ < n) {
        apply();
        a.Gauss();
        for (szt i = 0; i < m; i++) {
            g[i] = a[i][m];
        }
    }
    return -g[y - 1];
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
