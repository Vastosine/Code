// Problem : $name$ $url$
// Time    : $date$ $time$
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



vst Main(int = 0) {
    szt n;
    cin >> n;
    szt N = 1 << n;
    vst a(N), mx(N);
    for (szt i = n - 1; ~i; i--) {
        szt m = 1 << i;
        for (szt j = 0; j < m; j++) {
            cin >> a[m + j];
        }
    }
    cin >> a[0];
    mx = a;
    for (szt i = N - 1; i; i--) {
        if (i < N / 2) {
            szt ls = i << 1, rs = ls | 1;
            if (a[i] < mx[ls] && a[i] < mx[rs]) return {};
        }
        Max(mx[i >> 1], a[i]);
    }
    if (a[0] < mx[1]) return {};
    vst ans;
    auto f = [&] (auto &&f, szt u, szt x) -> void {
        if (u >= N / 2) {
            ans.push_back(a[u]);
            ans.push_back(x);
        } else {
            szt ls = u << 1, rs = ls | 1;
            if (mx[ls] > a[u]) swap(a[u], x); 
            f(f, u << 1, a[u]);
            f(f, (u << 1) | 1, x);
        }
    };
    f(f, 1, a[0]);
    return ans;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        if (ans.empty()) cout << "No Solution";
        else cout << ans << "\n";
        // cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
