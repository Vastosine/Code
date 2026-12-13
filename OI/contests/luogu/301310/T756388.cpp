// Problem : T756388 「ICerOI Round 2」Ex-Otogibanashi https://www.luogu.com.cn/problem/T756388?contestId=301310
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

auto Main(int = 0) {
    szt n, k, q;
    cin >> n >> k >> q;
    vst h, a, d;
    vi s;
    assign(n + 1, h, a, d, s);
    for (szt i = 1; i <= n; i++) cin >> h[i];
    for (szt i = 1; i <= n; i++) cin >> a[i];
    for (szt i = 1; i <= n; i++) cin >> d[i];
    auto is = [&] (szt x) {
        for (szt i = k < x ? x - k : 1; i <= min(x + k, n); i++) {
            if (x != i && a[i] >= a[x]) return false;
        }
        return true;
    };
    auto update = [&] (szt x) {
        bool k = 0;
        if (s[x] && a[x] > d[x]) {
            if (szt nx = x + s[x]; nx && nx <= n && h[x] > h[nx]) {
                k = 1;
                a[nx] += a[x] - d[x];
            }
            a[x] = d[x];
        }
        return k;
    };
    auto Update = [&] (szt x) {
        while (update(x)) x += s[x];
    };
    szt res = 0;
    while (q--) {
        szt op, x, y;
        cin >> op >> x;
        if (op == 3 || op == 4) {
            auto solve = [&] () {
                ll dx = op == 3 ? -1 : 1;
                for (int i = x; i && i <= n; i += dx) {
                    if (is(i)) return i;
                }
                return -1;
            };
            // cout << solve() << "\n";
            res ^= (solve() + M) % M;
        } else {
            cin >> y;
            if (op == 1) {
                if (y) Min(++s[x], 1);
                else Max(--s[x], -1);
                Update(x);
            } else if (op == 2) {
                szt ans = 0;
                for (szt i = x; i <= y; i++) {
                    ans += is(i);
                }
                // cout << ans << "\n";
                res ^= ans;
            } else {
                a[x] = y;
                Update(x);
            }
        }
    }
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
