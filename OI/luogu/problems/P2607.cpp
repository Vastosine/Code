// Problem : P2607 [ZJOI2008] 骑士 https://www.luogu.com.cn/problem/P2607
// Time    : 2026-12-11 12:03:15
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
szt n;
vst a, nxt, fa;
vector<vector<pst>> e;
vst dep;
vector<vst> f;

szt getF(szt x) {
    return fa[x] = !fa[x] || fa[x] == x ? x : getF(fa[x]);
}

pst dp(szt x, szt ign) {
    vst o(1, x);
    dep[x] = 1;
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        for (auto &[v, id] : e[u]) {
            if (id == ign || dep[v]) continue;
            o.push_back(v);
            dep[v] = 1;
        }
    }
    for (szt i = o.size() - 1; ~i; i--) {
        szt u = o[i];
        f[u][1] = a[u];
        f[u][0] = 0;
        for (auto &[v, id] : e[u]) {
            if (dep[v] == dep[u] + 1) {
                f[u][0] += max(f[v][0], f[v][1]);
                f[u][1] += f[v][0];
            }
        }
    }
    for (szt u : o) dep[u] = 0;
    return {f[x][0], f[x][1]};
}

szt solve(szt id) {
    auto [u, v] = dp(id, id);
    auto [p, q] = dp(nxt[id], id);
    return max({u + p, u + q, v + p});
}

auto Main(int = 0) {
    cin >> n;
    assign(n + 1, a, e, nxt, dep, fa);
    f.assign(n + 1, vst(2));
    for (szt i = 1; i <= n; i++) {
        cin >> a[i];
        szt x;
        cin >> x;
        e[i].push_back({x, i});
        e[x].push_back({i, i});
        nxt[i] = x;
        fa[getF(i)] = getF(x);
    }
    vst d(n + 1);
    szt ans = 0;
    for (szt u = 1; u <= n; u++) {
        if (u == getF(u)) {
            for (szt v = u; ; v = nxt[v]) {
                d[u] = 1;
                if (d[nxt[v]]) {
                    ans += solve(v);
                    break;
                }
            }
        }
    }
    return ans;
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
