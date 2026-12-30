// Problem : A. LRU https://codeforces.com/gym/745253/problem/A
// Time    : 2026-12-30 19:56:34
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

auto Main(int = 0) {
    szt n, k;
    cin >> n >> k;
    szt N = 1 << n;
    vd p(n);
    cin >> p;
    vector<vd> ini(n, vd(N));
    vector<vector<vd>> f(2, ini);
    for (szt i = 0; i < n; i++) f[0][i][0] = p[i];
    for (szt i = 0; i < 10000; i++) {
        szt cur = i & 1;
        f[!cur] = ini;
        for (szt j = 0; j < n; j++) {
            for (szt mask = 0; mask < N; mask++) {
                for (szt x = 0; x < n; x++) {
                    f[!cur][j][x == j ? 0 : mask | (1 << x)] += f[cur][j][mask] * p[x];
                }
                f[!cur][j][0] = p[j];
            }
        }
    }
    vd res(n);
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < N; j++) {
            if (popcnt(j) < k) res[i] += f[0][i][j];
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
