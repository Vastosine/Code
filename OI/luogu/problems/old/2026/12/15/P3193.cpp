// Problem : P3193 [HNOI2008] GT考试 https://www.luogu.com.cn/problem/P3193
// Time    : 2026-12-15 19:09:33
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

szt n, m, M;
class Matrix {
  public:
    using ll = long long;
    using vll = vector<ll>;
    Matrix(int n, int m) : n(n), m(m), a(n, vll(m)) {}
    Matrix(int n = 0) : Matrix(n, n) {}
    Matrix(const vector<vll> &data) : n(data.size()), m(data.empty() ? 0 : data[0].size()), a(data) {}

    static Matrix identity(int n) {
        Matrix a(n);
        for (int i = 0; i < n; i++) a[i][i] = 1;
        return a;
    }

    bool canMulti(const Matrix &matrix) const { return m == matrix.n; }

    Matrix operator*(const Matrix &matrix) const {
        if (!canMulti(matrix)) { assert(false); return {}; }
        Matrix ans(n, matrix.m);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < matrix.m; j++) {
                __int128 res = 0;
                for (int k = 0; k < m; k++) {
                    res += a[i][k] * matrix[k][j];
                }
                ans[i][j] = res % M;
            }
        }
        return ans;
    }

    Matrix &operator*=(const Matrix &matrix) { return *this = *this * matrix; };

    Matrix operator^(unsigned long long N) const {
        if (n != m) { assert(false); return {}; }
        Matrix cur = *this, res = identity(n);
        while (N) {
            if (N & 1) res *= cur;
            cur *= cur;
            N /= 2;
        }
        return res;
    }

    Matrix &operator^=(unsigned long long N) { return *this = *this ^ N; }

    vll &operator[](int id) { return a[id]; }
    const vll &operator[](int id) const { return a[id]; }
  private:
    int n, m;
    vector<vll> a;
};

vst getNext(const string &s) {
    szt n = s.length();
    vst nxt(n);
    for (szt i = 1; i < n; i++) {
        szt x = nxt[i - 1];
        while (x && s[x] != s[i]) x = nxt[x - 1];
        nxt[i] = x + (s[x] == s[i]);
    }
    return nxt;
}

string s;

auto Main(int = 0) {
    cin >> n >> m >> M >> s;
    Matrix a(m, m), p(m, 1), q(1, m);
    p[0][0] = 1;
    q[0].assign(m, 1);
    vst nxt = getNext(s);
    for (szt i = 0; i < m; i++) {
        for (int k = '0'; k <= '9'; k++) {
            szt cur = i;
            while (cur && s[cur] != k) cur = nxt[cur - 1];
            if (s[cur] == k) cur++;
            if (cur < m) a[cur][i]++;
        }
        // cout << a[i] << "\n";
    }
    auto x = (a ^ n);
    return (q * x * p)[0][0];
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
