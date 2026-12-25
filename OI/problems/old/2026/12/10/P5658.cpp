// Problem : P5658 [CSP-S 2019] 括号树 https://www.luogu.com.cn/problem/P5658
// Time    : 2026-12-10 20:04:53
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
vb a;
vector<vst> e;
vst fa, st, f;

void dfs(szt u = 1) {
    szt tmp = 0;
    f[u] = f[fa[u]];
    if (a[u]) st.push_back(1);
    else {
        tmp = st.back(), st.pop_back();
        if (st.empty()) st.push_back(0);
        f[u] += st.back();
        st.back()++;
    }
    for (szt v : e[u]) dfs(v);
    if (a[u]) st.pop_back();
    else {
        st.back()--;
        if (!st.back()) st.pop_back();
        st.push_back(tmp);
    }
}

auto Main(int = 0) {
    cin >> n;
    assign(n + 1, a, e, fa, st, f);
    for (szt i = 1; i <= n; i++) {
        char c;
        cin >> c;
        a[i] = c == '(';
    }
    for (szt i = 2; i <= n; i++) {
        cin >> fa[i];
        e[fa[i]].push_back(i);
    }
    st.push_back(1);
    dfs();
    szt ans = 0;
    for (szt i = 1; i <= n; i++) ans ^= i * f[i]; 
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
