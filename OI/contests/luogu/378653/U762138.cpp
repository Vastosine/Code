// Problem : U762138 [ECUSTPC 2026] 纠缠宿命 https://www.luogu.com.cn/problem/U762138?contestId=378653
// Time    : 2026-12-13 09:30:11
#include <algorithm>
#include <cmath>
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

szt cnt = 0, lim;

szt search(szt l, szt r, bool k = 0) {
    while (l < r) {
        if (cnt == lim) while (true);
        cnt++;
        szt x = (l + r) >> 1;
        if (k) cout << "? " << l << " " << x << "\n";
        else cout << "? " << x + 1 << " " << r << "\n";
        szt y;
        cin >> y;
        if ((y > 0) ^ k) l = x + 1;
        else r = x;
    }
    return l;
}

auto Main(int = 0) {
    szt n;
    cin >> n;
    cnt = 0;
    lim = ceil(1.5 * log2(1.0 * n)) + 2;
    szt x = search(1, n);
    szt y = search(n / x + 1, min(2 * n / x, x), true);
    // cout << "? " << y << " " << y << "\n";
    // cnt++;
    // szt z;
    // cin >> z;
    // if (!z) y = x;
    // cerr << cnt << "/" << ceil(1.5 * log2(n)) + 2 << "\n";
    return x * y;
}

int main() {
    // ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cout.flush();
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << "! " << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
