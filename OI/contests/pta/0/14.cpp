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

auto Main(int = 0) {
    szt n;
    cin >> n;
    vst c, p, fa, siz;
    vector<vst> e;
    assign(n + 1, c, p, fa, e, siz);
    for (szt i = 1; i <= n; i++) {
        szt k;
        cin >> c[i] >> p[i] >> k;
        while (k--) {
            szt x;
            cin >> x;
            e[i].push_back(x);
            fa[x] = i;
        }
    }
    szt rt = min_element(fa.begin() + 1, fa.end()) - fa.begin();
    vst o(1, rt);
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        for (szt v : e[u]) {
            o.push_back(v);
        }
    }
    vector<vst> f(n + 1, vst(2, INF));
    for (szt i = o.size() - 1; ~i; i--) {
        szt u = o[i];
        siz[u]++;
        siz[fa[u]] += siz[u];
        szt extra = 1, base = 0;
        for (szt v : e[u]) {
            if (siz[v] & 1) extra++;
            else base += f[v][0];
        }
        vst g(extra + 1, INF);
        g[0] = c[u] ? p[u] : 0;
        g[1] = c[u] ? 0 : p[u];
        for (szt v : e[u]) {
            if (siz[v] & 1) for (szt j = extra / 2 + 1; ~j; j--) {
                g[j] = min(g[j] + f[v][0], g[j - 1] + f[v][1]);
            }
        }
        f[u][0] = g[extra / 2] + base;
        if (extra & 1) f[u][1] = g[extra / 2 + 1] + base;
    }
    szt ans = f[rt][0];
    if (siz[rt] & 1) Min(ans, f[rt][1]);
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
