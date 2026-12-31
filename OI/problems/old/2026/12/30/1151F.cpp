// Problem : F. Sonya and Informatics https://codeforces.com/problemset/problem/1151/F
// Time    : 2026-12-30 15:10:26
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

const ll M = 1e9 + 7;

// template<ll M = M>
class Matrix {
  public:
    Matrix(szt n, szt m) : n(n), m(m), a(n, vll(m)) {}
    Matrix(szt n = 0) : Matrix(n, n) {}
    template<typename V>
    Matrix(const vector<V> &data, bool T = false) : n(data.size() * T + !T), m(data.size() * !T + T), a(n, vll(m)) {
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
        return N < 0 ? this->inv().second ^ (szt)(-N) : *this ^ (szt)N;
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
        auto mul = [&] (szt row, ll x) {
            for (szt i = 0; i < m; i++) (a[row][i] *= x) %= M;
        };
        auto add = [&] (szt row, szt ar, ll scale = 1) {
            for (szt i = 0; i < m; i++) (a[row][i] += a[ar][i] * scale % M) %= M;
        };
        szt row, col;
        for (row = 0, col = 0; row < n; row++, col++) {
            szt x;
            while (col < m && (x = findNonZero(col, row)) == n) col++;
            if (col == m) break;
            if (x != row) swap(a[x], a[row]);
            mul(row, inv(a[row][col]));
            for (szt i = 0; i < n; i++) {
                if (i != row && a[i][col]) add(i, row, M - a[i][col]);
            }
        }
        return {row, col};
    }

    bool operator==(const Matrix &p) const = default;
  private:
    szt n, m;
    vector<vll> a;
};

auto Main(int = 0) {
    szt n, k;
    cin >> n >> k;
    vst a(n);
    cin >> a;
    vst c(2);
    for (auto &x : a) c[x]++;
    szt st = 0;
    vst b = a;
    Sort(b);
    for (szt i = 0; i < n; i++) {
        st += a[i] ^ b[i];
    }
    st /= 2;
    szt m = min(c[0], c[1]);
    Matrix p(m + 1);
    szt iv = Matrix::inv(n * (n - 1) / 2);
    for (szt i = 0; i <= m; i++) {
        szt u = i * i, v = (c[0] - i) * (c[1] - i);
        if (i) p[i][i - 1] = u * iv % M;
        p[i][i] = (n * (n - 1) / 2 - u - v) * iv % M;
        if (i < m) p[i][i + 1] = v * iv % M;
    }
    Matrix s(m + 1);
    s[0][st] = 1;
    return (s * (p ^ k))[0][0];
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
