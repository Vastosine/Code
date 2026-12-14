// Problem : P5270 无论怎样神树大人都会删库跑路 https://www.luogu.com.cn/problem/P5270
// Time    : 2026-12-14 13:18:02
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

const szt M = 1e9 + 7, N = 1e5 + 1;
vst B;
void init() {
    B.assign(N + 1, 1);
    for (szt i = 1; i <= N; i++) {
        B[i] = B[i - 1] * M;
    }
}

vst sufHash(const vst &a) {
    szt n = a.size();
    vst res(n + 1);
    for (szt i = 1; i <= n; i++) {
        res[i] = (res[i - 1] + B[a[n - i]]);
    }
    return res;
}

szt Minus(szt x, szt y) {
    return (x - y);
}

auto Main(int = 0) {
    szt n, t, q;
    cin >> n >> t >> q;
    vst s(t);
    cin >> s;
    szt goal = sufHash(s).back();
    vector<vst> a(n);
    vst tmp, siz(n);
    for (szt i = 0; i < n; i++) {
        cin >> siz[i];
        tmp.resize(siz[i]);
        cin >> tmp;
        a[i] = sufHash(tmp);
    }
    szt m;
    cin >> m;
    vst b(m);
    cin >> b;
    for (auto &i : b) i--;
    szt ans = 0;
    vb has(m), vis(m);
    for (szt r = 0, l = -1, cur = 0, len = 0; r < q; r++) {
        if (vis[r % m] && r % m == q % m) {
            szt sum = 0;
            for (auto i : has) sum += i;
            ans += (q - r) / m * sum;
            break;
        }
        szt k = b[r % m];
        (cur += a[k].back());
        len += siz[k];
        while (len > t) {
            l++;
            len = Minus(len, siz[b[l % m]]);
            cur = Minus(cur, a[b[l % m]].back());
        }
        bool is = 0;
        if (len == t) is = cur == goal;
        else if (~l) {
            is = cur + a[b[l % m]][t - len] == goal;
        }
        ans += is;
        has[r % m] = is;
        if (~l) vis[r % m] = 1;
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
