#ifndef VAS_INIT
#define VAS_INIT

#include <bits/stdc++.h>

using namespace std; typedef long long ll; typedef vector<bool> vb; typedef vector<int> vi; typedef vector<ll> vll; typedef pair<int, int> pii; typedef pair<ll, ll> pll;
typedef unsigned long long szt; typedef vector<szt> vst; typedef pair<szt, szt> pst;
[[maybe_unused]] const ll INF = 1ll << 60; [[maybe_unused]] const int inf = 0x3fffffff;
template<typename A, typename B> istream &operator>>(istream &in, pair<A, B> &a) { return in >> a.first >> a.second; }
template<typename T> istream &operator>>(istream &in, vector<T> &a) { for (T &x : a) in >> x; return in; }
template<typename T> ostream &operator<<(ostream &out, const vector<T> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? " " : "") << a[i]; return out; }
template<typename T> ostream &operator<<(ostream &out, const vector<vector<T>> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? "\n" : "") << a[i]; return out; }
template<typename T> void Sort(vector<T> &a) { sort(a.begin(), a.end()); }
template<typename T, typename C> void Sort(vector<T> &a, C cmp) { sort(a.begin(), a.end(), cmp); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
template<typename T> void Unique(vector<T> &a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
int popcnt(szt x) { return __builtin_popcountll(x); }
using vd = vector<double>;


#endif
mt19937_64 rng;
double rndd() { return rng() / (double)(szt)-1; }
ll rnd(ll l, ll r) { return rng() % (r - l + 1) + l; }
#include <ctime>

void init() {}

using vd = vector<double>;

bool check(const string &s) {
    for (szt i = 1; i < s.length(); i++) if (s[i] != s[i - 1]) return false;
    return true;
}

szt run(string s, szt n) {
    szt t = 0;
    while (!check(s)) {
        t++;
        szt u = rnd(0, n - 1), v;
        while ((v = rnd(0, n - 1)) == u);
        s[v] = s[u];
    }
    return t;
}

auto Main(int = 0) {
    rng.seed(time(0));
    string s;
    cin >> s;
    szt n = s.length();
    szt T = 0;
    szt sum = 0;
    while (clock() < 1.8 * CLOCKS_PER_SEC) {
        sum += run(s, n);
        T++;
    }
    return sum * 1.0 / T;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << fixed << setprecision(1) << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
