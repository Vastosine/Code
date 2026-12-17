// Problem : P1659 [国家集训队] 拉拉队排练 https://www.luogu.com.cn/problem/P1659
// Time    : 2026-12-16 13:16:01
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
vst Manacher(const string &s) {
    szt n = s.length();
    vst f(n);
    for (szt i = 0, c = 0, r = 0; i < n; i++) {
        szt x = i < r ? min(f[c * 2 - i], r - i) : 1;
        while (i >= x && i + x < n && s[i - x] == s[i + x]) x++;
        f[i] = x;
        if (i + x > r) r = i + x, c = i;
    }
    return f;
}

const szt M = 19930726;

ll qpow(ll x, ll n, int m = M) {
    x = (x % m + m) % m;
    ll res = 1;
    while (n) {
        if (n & 1) (res *= x) %= m;
        x = x * x % m;
        n >>= 1;
    }
    return res % m;
}

ll Main(int = 0) {
    szt n, k;
    string s;
    cin >> n >> k >> s;
    vst r = Manacher(s);
    vst cnt(n + 1);
    for (auto i : r) cnt[i]++;
    for (szt i = n - 1; i; i--) {
        cnt[i] += cnt[i + 1];
    }
    szt res = 1;
    // cerr << r << "\n";
    for (szt i = n; i && k; i--) {
        if (cnt[i]) {
            szt x = min(k, cnt[i]);
            res = res * qpow(i * 2 - 1, x) % M;
            k -= x;
        }
    }

    if (k) return -1;

    return res;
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
