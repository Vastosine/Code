// Problem : P1379 八数码难题 https://www.luogu.com.cn/problem/P1379
// Time    : 2026-12-09 10:08:19
#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <set>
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

szt n = 3;

szt operator^(const vector<vst> &p, const vector<vst> &q) {
    szt ans = 0;
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < n; j++) {
            ans += p[i][j] != q[i][j];
        }
    }
    return ans;
}

const vector<vst> GOAL = {{1, 2, 3}, {8, 0, 4}, {7, 6, 5}};

szt operator*(const vector<vst> &a) { return a ^ GOAL; }

const int dir[][2] = {{1, 0}, {-1, 0}, {0, -1}, {0, 1}};
auto Main(int = 0) {
    vector<vst> a(n, vst(n));
    for (szt i = 0; i < n; i++) {
        for (szt j = 0; j < n; j++) {
            char c;
            cin >> c;
            a[i][j] = c - '0';
        }
    }
    priority_queue<pair<ll, vector<vst>>> q;
    set<vector<vst>> vis;
    map<vector<vst>, szt> dis;
    dis[a] = 0;
    q.push({-*a, a});
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        if (vis.find(u) != vis.end()) continue;
        vis.insert(u);
        // cout << u << "\n\n";
        szt x = 0, y = 0;
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < n; j++) {
                if (!u[i][j]) x = i, y = j;
            }
        }
        szt cd = dis[u];
        for (auto &[dx, dy] : dir) {
            szt nx = x + dx, ny = y + dy;
            if (nx < n && ny < n) {
                swap(u[x][y], u[nx][ny]);
                auto it = dis.find(u);
                if (szt nd = cd + 1; it == dis.end() || nd < dis[u]) {
                    dis[u] = nd;
                    szt h = *u;
                    if (!h) return nd;
                    q.push({-(nd + h), u});
                }
                swap(u[x][y], u[nx][ny]);
            }
        }
    }
    return 0ull;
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
