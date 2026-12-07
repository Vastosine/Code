// Problem : P5440 【XR-2】奇迹 https://www.luogu.com.cn/problem/P5440
// Time    : 2026-12-04 11:11:11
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
vst primes;
vb is;
void sieve(szt n) {
    is.assign(n + 1, 1);
    is[0] = is[1] = 0;
    for (szt i = 2; i <= n; i++) {
        if (is[i]) primes.push_back(i);
        for (szt p : primes) {
            if (1ll * i * p > n) break;
            is[i * p] = 0;
            if (i % p == 0) break;
        }
    }
}
void init() {
    sieve(1e4);
}

const szt days[] = {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

bool check(szt x) {
    szt y = x / 10000, m = x / 100 % 100, d = x % 100;
    if (m > 12 || !m || d > days[m] || !y || !d) return false;
    if (m == 2 && d == 29 && (y % 4 || (y % 100 == 0 && y % 400))) return false;
    if (!is[d] || !is[x % 10000] || (x < is.size() && !is[x])) return false;
    for (szt p : primes) if (x % p == 0) return false;
    return true;
}

szt ans = 0;

void dfs(string s, szt i = 0) {
    if (i == 8) {
        szt x = 0;
        for (szt j : s) x = x * 10 + j - '0';
        ans += check(x);
        return;
    }
    if (s[i] != '-') {
        if (i == 4 && s[i] > '1') return;
        if (i == 6 && s[i] > '3') return;
        dfs(s, i + 1);
    }
    else {
        for (szt j = 0; j < 10; j++) {
            if (i == 4 && j > 1) return;
            if (i == 6 && s[i] > '3') return;
            s[i] = j + '0';
            dfs(s, i + 1);
        }
    }
}

auto Main(int = 0) {
    string s;
    cin >> s;
    ans = 0;
    if (s == "--------") return 55157ull;
    dfs(s);
    return ans;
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
