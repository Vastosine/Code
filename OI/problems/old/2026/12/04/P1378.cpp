// Problem : P1378 油滴扩展 https://www.luogu.com.cn/problem/P1378
// Time    : 2026-12-04 11:30:51
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <iterator>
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
szt n;
vector<double> b(4);
vector<vector<double>> a, dis;
vst order;

const double PI = acos(-1);

double f() {
    double S = 0;
    vector<double> R(n);
    for (szt o = 0; o < order.size(); o++) {
        szt i = order[o];
        ll x = a[i][0], y = a[i][1];
        double r = min({abs(x - b[0]), abs(x - b[2]), abs(y - b[1]), abs(y - b[3])});
        for (szt j = 0; j < o; j++) {
            Min(r, max(dis[i][order[j]] - R[order[j]], 0.0));
        }
        R[i] = r;
        S += PI * r * r;
    }
    return abs((b[0] - b[2]) * (b[1] - b[3])) - S;
}

auto Main(int = 0) {
    cin >> n >> b;
    a.assign(n, vector<double>(2));
    cin >> a;
    double ans = 1e9;
    order.assign(n, 0);
    for (szt i = 0; i < n; i++) order[i] = i;
    vst st = order;
    dis.assign(n, vector<double>(n));
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < n; j++) {
            dis[i][j] = sqrt(pow(a[i][0] - a[j][0], 2) + pow(a[i][1] - a[j][1], 2));
        }
    }
    while (true) {
        Min(ans, f());
        next_permutation(order.begin(), order.end());
        if (order == st) break;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << fixed << setprecision(0) << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
