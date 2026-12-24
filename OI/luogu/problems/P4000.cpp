// Problem : P4000 斐波那契数列 https://www.luogu.com.cn/problem/P4000
// Time    : 2026-12-24 10:24:37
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

class BigInt {
  public:
    typedef unsigned long long size_t;
    typedef std::string string;
    BigInt() : sig(false) {}
    template<typename T> BigInt(const T &x) { set(x); }
    template<typename T> BigInt operator=(const T &x) { return set(x), *this; }
    void clear() { a.clear(), sig = false; }
    size_t operator[](size_t i) const { return a[i]; }
    size_t &operator[](size_t i) { return a[i]; }
    signed sign() const { return *this ? sig ? -1 : 1 : 0; }
    BigInt abs() const { return BigInt(a); }
    
    // Set BigInt with Other Types
    template<typename T>
    void set(const T &X) {
        T x = X;
        clear();
        if (x < 0) x = -x, sig = true;
        while (x) a.push_back(x % MOD), x /= MOD;
    }

    void set(const string &s) {
        clear();
        if (s[0] == '-') sig = true;
        size_t n = s.length() - sig;
        a.assign((n - 1) / BASE + 1, 0);
        for (size_t i = (n - 1) / BASE, j = sig; i + 1; i--) {
            do {
                (a[i] *= 10) += s[j++] - '0';
            } while ((n + sig - j) % BASE);
        }
        clear_zero();
    }

    void set(const char *s) { set((string)s); }

    BigInt operator-() const {
        BigInt ans = *this;
        ans.sig ^= (bool)*this;
        return ans;
    }

    // Transfer to Other Types
    // template<typename T>
    operator long long() const {
        long long ans = (size_t)*this;
        if (sig) ans = -ans;
        return ans;
    }

    operator size_t() const {
        size_t ans = 0;
        for (size_t i : a) {
            (ans *= MOD) += i;
        }
        return ans;
    }

    operator bool() const { return !a.empty(); }

    operator string() const {
        if (!*this) return "0";
        string ans;
        if (sig) ans = "-";
        for (size_t i = size() - 1; i + 1; i--) {
            string s = std::to_string(a[i]);
            if (i + 1 < size()) {
                ans += string(BASE - s.length(), '0');
            }
            ans += s;
        }
        return ans;
    }

    // Input And Output
    friend std::istream &operator>>(std::istream &in, BigInt &bigInt) {
        string s;
        in >> s;
        bigInt = s;
        return in;
    }

    friend std::ostream &operator<<(std::ostream &out, const BigInt &bigInt) {
        return out << (string)bigInt;
    }

    // BigInt Compare BigInt
    bool operator==(const BigInt &bigInt) const {
        return (a.empty() && bigInt.a.empty()) || 
            (a == bigInt.a && sign() == bigInt.sign());
    }

    bool operator<(const BigInt &bigInt) const {
        if (sign() != bigInt.sign()) return sign() < bigInt.sign();
        if (size() != bigInt.size()) return sig ^ (size() < bigInt.size());
        for (size_t i = size() - 1; i + 1; i--) {
            if (a[i] != bigInt[i]) {
                return sig ^ (a[i] < bigInt[i]);
            }
        }
        return false;
    }

    bool operator!=(const BigInt &bigInt) const { return !(*this == bigInt); }
    bool operator> (const BigInt &bigInt) const { return bigInt < *this; }
    bool operator<=(const BigInt &bigInt) const { return !(bigInt < *this); }
    bool operator>=(const BigInt &bigInt) const { return !(*this < bigInt); }

    // BigInt Compare Other Types
    template<typename T> bool operator==(const T &x) const { return *this == (BigInt)x; }
    template<typename T> bool operator< (const T &x) const { return *this <  (BigInt)x; }
    template<typename T> bool operator!=(const T &x) const { return *this != (BigInt)x; }
    template<typename T> bool operator> (const T &x) const { return *this >  (BigInt)x; }
    template<typename T> bool operator<=(const T &x) const { return *this <= (BigInt)x; }
    template<typename T> bool operator>=(const T &x) const { return *this >= (BigInt)x; }

    // Other Types Compare BigInt
    template<typename T> friend bool operator==(const T &x, const BigInt &bigInt) { return (BigInt)x == bigInt; }
    template<typename T> friend bool operator< (const T &x, const BigInt &bigInt) { return (BigInt)x <  bigInt; }
    template<typename T> friend bool operator!=(const T &x, const BigInt &bigInt) { return (BigInt)x != bigInt; }
    template<typename T> friend bool operator> (const T &x, const BigInt &bigInt) { return (BigInt)x >  bigInt; }
    template<typename T> friend bool operator<=(const T &x, const BigInt &bigInt) { return (BigInt)x <= bigInt; }
    template<typename T> friend bool operator>=(const T &x, const BigInt &bigInt) { return (BigInt)x >= bigInt; }
    
    // operator (BigInt op BigInt)
    BigInt operator+(const BigInt &bigInt) const {
        if (sign() != bigInt.sign()) {
            if (!bigInt) return *this;
            if (!*this) return bigInt;
            return *this - (-bigInt);
        }
        BigInt ans;
        ans.sig = sig;
        size_t n = size(), m = bigInt.size(), add = 0;
        for (size_t i = 0; i < n || i < m || add; i++) {
            if (i < n) add += a[i];
            if (i < m) add += bigInt[i];
            ans.a.push_back(add % MOD);
            add = add / MOD;
        }
        return ans;
    }

    BigInt operator-(const BigInt &bigInt) const { 
        if (sign() != bigInt.sign()) {
            if (!bigInt) return *this;
            if (!*this) return -bigInt;
            return *this + (-bigInt);
        }
        if ((*this < bigInt) ^ sig) return -(bigInt - *this);
        BigInt ans = *this;
        size_t n = size(), m = bigInt.size();
        for (size_t i = 0; i < n; i++) {
            if (i < m) ans[i] -= bigInt[i];
            if (ans[i] + MOD < MOD) ans[i] += MOD, ans[i + 1]--;
            else if (i >= m) break;
        }
        ans.clear_zero();
        return ans;
    }

    BigInt operator*(const BigInt &bigInt) const {
        if (!*this || !bigInt) return BigInt();
        BigInt ans;
        ans.sig = sig ^ bigInt.sig;
        size_t add = 0, n = size(), m = bigInt.size();
        for (size_t i = 0; ; i++) {
            if (!add && i >= n + m - 1) break;
            size_t ADD = add / MOD, j = 0;
            add %= MOD;
            if (i >= m) j = i - m + 1;
            for (; j <= i && j < n; j++) {
                add += a[j] * bigInt[i - j];
                ADD += add / MOD;
                add %= MOD; 
            }
            ans.a.push_back(add);
            add = ADD;
        }
        return ans;
    }

    BigInt operator/(const BigInt &bigInt) const {
        if (!bigInt) throw std::exception();
        if (!*this) return BigInt();
        BigInt x = this->abs(), y = bigInt.abs(), ans;
        ans.sig = sig ^ bigInt.sig;
        if (x < y) return BigInt();
        if (y.back() >= 10) {
            size_t t = 10;
            while (y.back() * t < MOD) t *= 10;
            x *= t;
            y *= t;
        }
        size_t e = x.size() - y.size(), top = y.back();
        BigInt z = y.switch_to(e);
        ans.a.assign(e + 1, 0);
        while (true) {
            while (x > y && x.size() > z.size()) {
                x -= z * (MOD / (top + 1));
                ans[e] += MOD / (top + 1);
            }
            if (x < y) break;
            size_t add = 0;
            while (x.size() == z.size() && (add = x.back() / (top + 1))) {
                x -= z * add;
                ans[e] += add;
            }
            while (x >= z) {
                x -= z;
                ans[e]++;
            }
            z = z.switch_to(-1);
            e--;
        }
        ans.clear_zero();
        return ans;
    }

    BigInt operator%(const BigInt &bigInt) const {
        return *this - *this / bigInt * bigInt; 
    }

    // operator (BigInt op Other Types, Other Types op BigInt, BigInt op= Types)
    template<typename T> BigInt operator+(const T &x) const { return *this + (BigInt)x; }
    template<typename T> friend BigInt operator+(const T &x, const BigInt &bigInt) { return BigInt(x) + bigInt; }
    template<typename T> BigInt &operator+=(const T &x) { return *this = *this + x; }

    template<typename T> BigInt operator-(const T &x) const { return *this - (BigInt)x; }
    template<typename T> friend BigInt operator-(const T &x, const BigInt &bigInt) { return BigInt(x) - bigInt; }
    template<typename T> BigInt &operator-=(const T &x) { return *this = *this - x; }

    template<typename T> 
    BigInt operator*(const T &X) const {
        T x = X;
        if (x > 1e9 || x < -1e9) return *this * (BigInt) x;
        BigInt ans;
        if (x < 0) ans.sig = true, x = -x;
        size_t n = size(), add = 0;
        for (size_t i = 0; i < n || add; i++) {
            if (i < n) add += x * a[i];
            ans.a.push_back(add % MOD);
            add /= MOD;
        }
        return ans;
    }
    template<typename T> friend BigInt operator*(const T &x, const BigInt &bigInt) { return bigInt * x; }
    template<typename T> BigInt &operator*=(const T &x) { return *this = *this * x; }

    template<typename T>
    BigInt operator/(const T &X) const {
        if (!X) throw std::exception();
        if (!*this) return BigInt();
        if (X > 1e9 || X < -1e9) return *this / (BigInt)X;
        size_t add = 0;
        BigInt ans;
        ans.sig = sig ^ (X < 0);
        ans.a.assign(size(), 0);
        T x = X;
        if (x < 0) x = -x;
        for (size_t i = size() - 1; i + 1; i--) {
            (add *= MOD) += a[i];
            ans[i] += add / x;
            add %= x;
        }
        ans.clear_zero();
        return ans;
    }
    template<typename T> friend BigInt operator/(const T &x, const BigInt &bigInt) { return (BigInt)x / bigInt; }
    template<typename T> BigInt &operator/=(const T &x) { return *this = *this / x; }

    template<typename T> BigInt operator%(const T &x) const { return *this - *this / x * x; }
    template<typename T> friend BigInt operator%(const T &x, const BigInt &bigInt) { return new BigInt(x) % bigInt; }
    template<typename T> BigInt &operator%=(const T &x) { return *this = *this % x; }

  private:

    std::vector<size_t> a;
    bool sig;
    static const size_t BASE = 8;
    static const size_t MOD = 1e8;

    void clear_zero() { while (!a.empty() && !a.back()) a.pop_back(); }
    size_t size() const { return a.size(); }
    size_t &back() { return a.back(); }
    size_t back() const { return a.back(); }
    BigInt(const std::vector<size_t> &a, bool sig = false) : a(a), sig(sig) {}
    BigInt switch_to(long long x) const {
        if (!x) return *this;
        long long n = size();
        if (x + n < 0) return BigInt();
        BigInt ans;
        ans.sig = sig;
        ans.a.assign(x + n, 0);
        for (size_t i = x < 0 ? -x : 0; i < n; i++) {
            ans[i + x] = a[i];
        }
        return ans;
    }
};

szt M = 1e9 + 7;

// template<szt M = M>
class Matrix {
  public:
    using ll = long long;
    using vd = vector<ll>;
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

    vd &operator[](szt id) { return a[id]; }
    const vd &operator[](szt id) const { return a[id]; }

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
            for (szt j = 0; j < p.m; j++) res[i][j + m] = p[i][j];
        }
        return res;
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
                if (i != row) add(i, row, M - a[i][col]);
            }
        }
        return {row, col};
    }

    bool operator<=>(const Matrix &p) const = default;
  private:
    szt n, m;
    vector<vd> a;
};

vst split(szt x) {
    vst lst;
    for (szt p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            lst.push_back(p);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) lst.push_back(x);
    return lst;
}

szt phi(szt x) {
    szt res = x;
    for (szt p : split(x)) {
        res = res * (p - 1) / p;
    }
    return res;
}

__int128 sqr(__int128 x) { return x * x; }

auto Main(int = 0) {
    BigInt n;
    cin >> n >> M;
    szt p = phi(M);
    szt k = n % p + p;
    Matrix a = vector<vll> {{0, 1}, {1, 1}};
    for (M = 2; M < 300; M++) for (szt i = 1; i <= M * M * 2; i++) {
        auto res = ((Matrix)vll{0, 1} * (a ^ i));
        if (res[0] == vll{0, 1}) {
            cout << M << " " << i << " " << ll(sqr(sqr(M * (M + 1) * (M - 1) * phi(M))) % i) << "\n";
            break;
        }
    }
    return ((Matrix)vll{0, 1} * (a ^ k))[0][0];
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
