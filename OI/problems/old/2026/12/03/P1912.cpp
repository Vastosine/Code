// Problem : P1912 [NOI2009] 诗人小G https://www.luogu.com.cn/problem/P1912
// Time    : 2026-12-03 21:08:27
#include <algorithm>
#include <deque>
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

using ld = long double;
szt n, L, P;
vst a, pre, s, lt, rt, opt;
vector<ld> f;
vector<string> str;

szt abs(szt x, szt y) {
    return x > y ? x - y : y - x;
}


ld qpow(ld x, ll n) {
    ld res = 1;
    while (n) {
        if (n & 1) {
            res *= x;
        }
        x = x * x;
        n >>= 1;
    }
    return res;
}

ld w(szt j, szt i) {
    return qpow(abs(s[i], L + s[j] + 1), P) + f[j];
}


auto Main(int = 0) {
    cin >> n >> L >> P;
    assign(n + 1, a, pre, s, f, str, lt, rt, opt);
    for (szt i = 1; i <= n; i++) {
        cin >> str[i];
        a[i] = str[i].length();
        pre[i] = a[i] + pre[i - 1];
        s[i] = pre[i] + i;
    }
    deque<int> q;
    f.assign(n + 1, INF);
    f[0] = 0;
    q.push_back(0);
    rt[0] = n;
    for (szt j = 1; j <= n; j++) {
        if (!q.empty() && rt[q.front()] < j) q.pop_front();
        if (!q.empty()) lt[q.front()] = j;
        opt[j] = q.front();
        f[j] = w(opt[j], j);
        while (!q.empty() && w(j, lt[q.back()]) < w(q.back(), lt[q.back()])) q.pop_back();
        if (q.empty()) {
            lt[j] = j;
            rt[j] = n;
            q.emplace_back(j);
        } else if (w(j, rt[q.back()]) >= w(q.back(), rt[q.back()])) {
            if (rt[q.back()] < n) {
                lt[j] = rt[q.back()] + 1;
                rt[j] = n;
                q.emplace_back(j);
            }
        } else {
            szt l = lt[q.back()], r = rt[q.back()];
            while (l < r - 1) {
                szt mid = (l + r) >> 1;
                if (w(j, mid) < w(q.back(), mid)) r = mid;
                else l = mid;
            }
            rt[q.back()] = l;
            lt[j] = r;
            rt[j] = n;
            q.emplace_back(j);
        }
    }
    if (f[n] > 1e18) {
        cout << "Too hard to arrange\n";
    } else {
        cout << (szt) f[n] << "\n";
        vst lst;
        for (szt i = n; i; i = opt[i]) lst.push_back(i);
        reverse(lst.begin(), lst.end());
        for (szt i = 0, j = 1; i < lst.size(); i++) {
            while (j <= lst[i]) cout << str[j] << " \n"[j == lst[i]], j++;
        }
    }
    return "--------------------";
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
