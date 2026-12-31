// Problem : P3317 [SDOI2014] 重建 https://www.luogu.com.cn/problem/P3317
// Time    : 2026-12-30 12:02:06
#include <algorithm>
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

using vd = vector<double>;

template<typename Matrix>
double det(Matrix a) {
    szt n = a.size();
    double res = 1;
    for (szt i = 0; i < n; i++) {
        szt tr = i;
        for (szt j = i + 1; j < n; j++) if (a[j][i] > a[tr][i]) tr = i;
        if (abs(a[tr][i]) < 1e-10) return 0;
        if (i != tr) swap(a[i], a[tr]), res = -res;
        if (a[i][i] != 1) {
            (res *= a[i][i]);
            double iv = 1 / a[i][i];
            for (szt j = i; j < n; j++) (a[i][j] *= iv);
        }
        for (szt j = i + 1; j < n; j++) if (a[j][i]) {
            for (szt k = n - 1; k + 1 > i; k--) {
                (a[j][k] -= a[j][i] * a[i][k]);
            }
        }
    }
    // cerr << a << "\n";
    return res;
}

auto Main(int = 0) {
    szt n;
    cin >> n;
    vector<vd> a(n, vd(n));
    cin >> a;
    double base = 1;
    for (szt u = 0; u < n; u++) {
        for (szt v = 0; v < n; v++) {
            if (u != v && abs(1 - a[u][v]) < 1e-8) a[u][v] = 1 - 1e-6;
        }
        for (szt v = u + 1; v < n; v++) {
            base *= (1 - a[u][v]);
        }
    }
    for (szt u = 0; u < n; u++) {
        double s = 0;
        for (szt v = 0; v < n; v++) {
            if (u != v) s -= a[u][v] = -a[u][v] / (1 - a[u][v]);
        }
        a[u][u] = s;
    }
    a.resize(n - 1);
    for (auto &i : a) i.resize(n - 1);
    // cerr << a << "\n";
    // cerr << base << "\n";
    return det(a) * base;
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
