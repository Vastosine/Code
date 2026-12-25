// Problem : P4072 [SDOI2016] 征途 https://www.luogu.com.cn/problem/P4072
// Time    : 2026-12-03 18:56:41
#include <algorithm>
#include <deque>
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

szt n, m;
vst a, pre, s, f, g, opt, L, R;

szt sqr(szt x, szt y) {
    szt z = x > y ? x - y : y - x;
    return z * z;
}

szt w(szt j, szt i) {
    return sqr(s[i] - s[j], pre[n]) + g[j];
}

auto Main(int = 0) {
    cin >> n >> m;
    assign(n + 1, a, pre, s, f, g, opt, L, R);
    for (szt i = 1; i <= n; i++) {
        cin >> a[i];
        pre[i] = pre[i - 1] + a[i];
        s[i] = pre[i] * m;
    }
    g.assign(n + 1, INF);
    g[0] = 0;
    for (szt k = 1; k <= m; k++) {
        deque<szt> q;
        // for (szt i = 0; i <= n; i++) {
        //     for (szt j = 0; j <= n; j++) {
        //         cout << w(i, j) << " ";
        //     }
        //     cout << "\n";
        // }
        // cout << "\n";
        for (szt j = 0; j <= n; j++) {
            if (!q.empty() && R[q.front()] < j) q.pop_front();
            if (!q.empty()) L[q.front()] = j;
            while (!q.empty() && w(j, L[q.back()]) < w(q.back(), L[q.back()])) q.pop_back();
            if (q.empty()) {
                L[j] = j;
                R[j] = n;
                q.emplace_back(j);
            } else if (w(j, R[q.back()]) >= w(q.back(), R[q.back()])) {
                if (R[q.back()] < n) {
                    L[j] = R[q.back()] + 1;
                    R[j] = n;
                    q.emplace_back(j);
                }
            } else {
                szt l = L[q.back()], r = R[q.back()];
                while (l < r - 1) {
                    szt mid = (l + r) >> 1;
                    if (w(j, mid) < w(q.back(), mid)) r = mid;
                    else l = mid;
                }
                R[q.back()] = l;
                L[j] = r;
                R[j] = n;
                q.emplace_back(j);
            }
            opt[j] = q.front();
            f[j] = w(opt[j], j);
        }
        g = f;
        // cout << opt << "\n";
    }
    return f[n] / m;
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
