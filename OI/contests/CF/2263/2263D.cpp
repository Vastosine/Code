// Problem : D. Culling Game https://codeforces.com/contest/2263/problem/D
// Time    : 2026-12-04 12:20:15
#include <algorithm>
#include <iostream>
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

struct BitTree {
    static szt lowbit(szt x) { return x & -x; }

    szt n;
    vll a;

    BitTree(szt n) : n(n), a(n + 1) {}

    void add(szt i, ll x) {
        for (szt j = i; j <= n; j += lowbit(j)) {
            a[j] += x;
        }
    }

    ll query(szt r) {
        ll res = 0;
        for (szt j = min(r, n); j; j -= lowbit(j)) res += a[j];
        return res;
    }

    ll query(szt l, szt r) { return query(r) - query(l - 1); }
};

auto Main(int = 0) {
    szt n;
    cin >> n;
    vst a(n + 1), order(n + 1);
    for (szt i = 1; i <= n; i++) cin >> a[i];
    for (szt i = 1; i <= n; i++) cin >> order[i];
    BitTree t(n);
    set<szt> s;
    vst ans(n + 1);
    for (szt _ = n; _; _--) {
        szt i = order[_];
        auto it = s.lower_bound(i);
        szt st = i;
        if (it != s.begin()) {
            szt pre = *--it;
            if (t.query(pre, i - 1) >= a[i]) {
                st = pre;
            } else {
                s.insert(i);
            }
        } else s.insert(i);
        t.add(i, a[i]);

        while ((it = s.upper_bound(i)) != s.end() && t.query(st, *it - 1) >= a[*it]) {
            s.erase(it);
        }
        ans[_] = s.size();
    }
    for (szt i = 1; i <= n; i++) cout << ans[i] - 1 << " ";
    return "";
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
