// Problem : T713574 「ICerOI Round 2」Number 题 https://www.luogu.com.cn/problem/T713574?contestId=301310
// Time    : 2026-12-12 14:00:13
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
template<typename T> void Unique(vector<T> &a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}

const int M = 998244353;
szt n, q, k;
vst pk;
vector<vector<vst>> f;

void initf(szt x) {
    for (szt i = 0; i < f[x].size(); i++) {
        for (szt j = 0; j < f[x][i].size(); j++) {
            f[x][i][j] = 0;
        }
    }
}

szt calc(const string &s) {
    szt len = s.length();
    initf(0);
    f[0][0][1] = 1;
    for (szt i = 0; i < len; i++) {
        initf((i + 1) & 1);
        for (szt j = 0; j <= i; j++) {
            for (szt t = 0; t < 2; t++) if (f[i & 1][j][t]) {
                for (int x = 0; x <= (t ? s[i] - '0' : 1); x++) {
                    (f[(i + 1) & 1][j + x][t && x == s[i] - '0'] += f[i & 1][j][t]) %= M;
                }
            }
        }
    }
    szt ans = 0;
    for (szt i = 0; i <= len; i++) {
        (ans += pk[i / 2] * ((f[len & 1][i][0] + f[len & 1][i][1]) % M) % M) %= M;
    }
    return ans;
}

void inv(char &x) {
    x = '0' + (x == '0');
}

auto Main(int = 0) {
    string s;
    cin >> n >> q >> k >> s;
    pk.assign(n + 1, 1);
    for (szt i = 1; i <= n; i++) pk[i] = pk[i - 1] * k % M;
    f.assign(2, vector<vst>(n + 1, vst(2)));
    while (q--) {
        szt op, x, y;
        cin >> op >> x;
        if (op == 1) inv(s[x - 1]);
        // else cin >> y, cout << calc(s.substr(x - 1, y - x + 1)) << "\n";
        else cin >> y, cout << calc(s.substr(x - 1)) - calc(s.substr(y)) << "\n";
    }
    return 0;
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
