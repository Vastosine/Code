// Problem : A. Tree Array https://codeforces.com/gym/745339/problem/A
// Time    : 2027-01-01 09:29:49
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

const ll M = 1e9 + 7;

ll qpow(ll x, ll n, ll m = M) {
    x = (x % m + m) % m;
    ll res = 1;
    while (n) {
        if (n & 1) (res *= x) %= m;
        x = x * x % m;
        n >>= 1;
    }
    return res % m;
}

// m need to be prime
ll inv(ll x, ll m = M) {
    return qpow(x, m - 2, m);
}

const szt i2 = inv(2);

auto Main(int = 0) {
    szt n;
    cin >> n;
    vector<vst> e(n + 1), dis(n + 1, vst(n + 1, INF));
    for (szt i = 1; i < n; i++) {
        szt u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    auto bfs = [&] (szt s) {
        vst o{s};
        dis[s][s] = 0;
        for (szt i = 0; i < o.size(); i++) {
            szt u = o[i];
            for (szt v : e[u]) {
                if (dis[s][v] > dis[s][u]) {
                    dis[s][v] = dis[s][u] + 1;
                    o.push_back(v);
                }
            }
        }
    };
    for (szt i = 1; i <= n; i++) bfs(i);
    vector<vst> P(n + 1, vst(n + 1));
    P[0].assign(n + 1, 1);
    for (szt i = 1; i <= n; i++) {
        for (szt j = 1; j <= n; j++) {
            P[i][j] = (P[i][j - 1] + P[i - 1][j]) * i2 % M;
        }
    }
    szt res = 0;
    for (szt r = 1; r <= n; r++) {
        for (szt u = 2; u <= n; u++) {
            for (szt v = 1; v < u; v++) {
                szt p = (dis[u][r] + dis[u][v] - dis[v][r]) / 2;
                szt q = (dis[v][r] + dis[u][v] - dis[u][r]) / 2;
                (res += P[p][q]) %= M;
            }
        }
    }
    return res * inv(n) % M;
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
