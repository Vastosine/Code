// Problem : D2. Add and Protect (hard version) https://codeforces.com/contest/2297/problem/D2
// Time    : 2026-12-15 22:36:24
#include <algorithm>
#include <iostream>
#include <numeric>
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

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) return x = 1, y = 0, a;
    ll x0, y0;
    ll g = exgcd(b, a % b, x0, y0);
    x = y0;
    y = x0 - a / b * y0;
    return g;
}

ll exgcdN(ll a, ll b, ll &x, ll &y) {
    ll g = exgcd(a, b, x, y);
    if (g < 0) {
        g = -g, x = -x, y = -y;
    }
    return g;
}

ll inv(ll x, ll n) {
    ll p, q;
    exgcdN(x, n, p, q);
    return (p % n + n) % n;
}

auto Main(int = 0) {
	szt n, m;
	cin >> n >> m;
	vst a(n);
	cin >> a;
    if (n == 1) {
        cout << a[0] << "\n";
        return vst{0};
    }
    szt goal = n * (m - 1);
    szt g = gcd(n - 1, m);
    szt s = 0;
    for (szt i : a) s += m - 1 - i;
    szt ans = goal - (s % g);
    cout << ans << "\n";
    vst b(n, m - 1);
    b[0] -= s % g;
    vst f(n);
    szt ex = 0;
    for (szt i = 0; i < n; i++) {
        szt x = a[i] + m - b[i];
        f[i] = x;
        ex += x;
    }
    ex = (m - ex % m) % m;
    szt t = ex / g * inv((n - 1) / g, m / g);
    // while (t * (n - 1) % m != ex) t++;
    // cerr << ex << " " << t << "\n";
    for (szt i = 0; i < n; i++) {
        (f[i] += t) %= m;
    }
    auto check = [&] () {
		szt s = 0;
		for (auto x : f) s += x;
        szt res = 0;
		for (szt j = 0; j < n; j++) {
			res += (a[j] + s - f[j]) % m;
		}
        return res == ans;
    };
    // cerr << check();
    return f;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
