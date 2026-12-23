#ifndef VAS_INIT
#define VAS_INIT

#include <bits/stdc++.h>

using namespace std; typedef long long ll; typedef vector<bool> vb; typedef vector<int> vi; typedef vector<ll> vll; typedef pair<int, int> pii; typedef pair<ll, ll> pll;
typedef unsigned long long szt; typedef vector<szt> vst; typedef pair<szt, szt> pst;
[[maybe_unused]] const ll INF = 1ll << 60; [[maybe_unused]] const int inf = 0x3fffffff;
template<typename A, typename B> istream &operator>>(istream &in, pair<A, B> &a) { return in >> a.first >> a.second; }
template<typename T> istream &operator>>(istream &in, vector<T> &a) { for (T &x : a) in >> x; return in; }
template<typename T> ostream &operator<<(ostream &out, const vector<T> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? " " : "") << a[i]; return out; }
template<typename T> ostream &operator<<(ostream &out, const vector<vector<T>> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? "\n" : "") << a[i]; return out; }
template<typename T> void Sort(vector<T> &a) { sort(a.begin(), a.end()); }
template<typename T, typename C> void Sort(vector<T> &a, C cmp) { sort(a.begin(), a.end(), cmp); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
template<typename T> void Unique(vector<T> &a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
int popcnt(szt x) { return __builtin_popcountll(x); }


#endif
#include <cmath>
#include <vector>

using Comp = complex<double>;
using vc = vector<Comp>;

const double PI = acos(-1);

szt get2k(szt n) { return n--, n |= n >> 1, n |= n >> 2, n |= n >> 4, n |= n >> 8, n |= n >> 16, n |= n >> 32, ++n; }

vc FFT(const vc &a, szt n, int rev = 1) {
    if (n <= 1) return a;
    vector<vc> b(2, vc(n >> 1));
    for (szt i = 0; i < a.size(); i++) {
        b[i & 1][i >> 1] = a[i];
    }
    b[0] = FFT(b[0], n >> 1, rev);
    b[1] = FFT(b[1], n >> 1, rev);
    Comp cur = 1, step = exp(Comp(0, 2 * PI * rev / n));
    vc res(n);
    for (szt i = 0; i < n >> 1; i++) {
        res[i] = b[0][i] + cur * b[1][i];
        res[i + (n >> 1)] = b[0][i] - cur * b[1][i];
        cur *= step;
    }
    return res;
}

vc mul(const vc &a, const vc &b) {
    vc ans(a.size());
    for (szt i = 0; i < a.size(); i++) {
        ans[i] = a[i] * b[i];
    }
    return ans;
}

ll f(double x) {
    if (x > 0) return x + 0.5;
    else return x - 0.5;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    szt n, m;
    cin >> n >> m;
    n++;
    m++;
    vc a(n), b(m);
    cin >> a >> b;
    szt p = get2k(n + m - 1);
    
    auto ans = FFT(mul(FFT(a, p), FFT(b, p)), p, -1);
    vll res;
    for (auto i : ans) res.push_back(f(i.real() / p));
    // while (res.size() > 1 && !res.back()) res.pop_back();
    res.resize((n + m - 1));
    cout << res;
    return 0;
}