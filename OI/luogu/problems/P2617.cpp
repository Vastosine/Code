// Problem : P2617 Dynamic Rankings https://www.luogu.com.cn/problem/P2617
// Time    : 2026-12-02 11:38:03
#include <algorithm>
#include <cmath>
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

struct SegTree {
#define mid ((l + r) >> 1)
#define Ls ls[p], l, mid
#define Rs rs[p], mid + 1, r
    SegTree(szt n) : n(n) {} 

    szt newNode() {
        ls.push_back(0);
        rs.push_back(0);
        a.push_back(0);
        if (a.size() == 1) newNode();
        return a.size() - 1;
    }

    szt &add(szt &p, szt i, ll x) { return p = add(p, 1, n, i, x); }
    ll query(szt p, szt l, ll r) { return query(p, 1, n, l, r); }

    szt n;
    vst ls, rs;
    vll a;
    szt add(szt p, szt l, szt r, szt i, ll x) {
        if (!p) p = newNode();
        if (l == r) return a[p] += x, p;
        i <= mid ? ls[p] = add(Ls, i, x) : rs[p] = add(Rs, i, x);
        a[p] = a[ls[p]] + a[rs[p]];
        return p;
    }

    ll query(szt p, szt l, szt r, szt L, szt R) {
        if (l > R || L > r) return 0;
        if (l >= L && r <= R) return a[p];
        return query(Ls, L, R) + query(Rs, L, R);
    }
};


szt lowbit(szt x) { return x & -x; }

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vst a(n + 1), value;
    vector<vst> Q(m);
    for (szt i = 1; i <= n; i++) cin >> a[i], value.push_back(a[i]);
    for (auto &i : Q) {
        char c;
        cin >> c;
        i.assign(c == 'Q' ? 3 : 2, 0);
        cin >> i;
        if (c == 'C') value.push_back(i[1]);
    }
    Unique(value);
    auto f = [&] (szt x) { return lower_bound(value.begin(), value.end(), x) - value.begin() + 1; };
    for (szt i = 1; i <= n; i++) a[i] = f(a[i]);
    for (auto &i : Q) {
        if (i.size() == 2) i[1] = f(i[1]);
    }

    SegTree s(value.size());
    vst rt(n + 1);
    for (szt i = 1; i <= n; i++) {
        for (szt j = i; j <= n; j += lowbit(j)) {
            s.add(rt[j], a[i], 1);
        }
    }
    auto getlst = [&] (szt x) {
        vst lst;
        for (szt i = x; i; i -= lowbit(i)) {
            lst.push_back(rt[i]);
        }
        return lst;
    };
    for (auto &i : Q) {
        if (i.size() == 2) {
            for (szt j = i[0]; j <= n; j += lowbit(j)) {
                s.add(rt[j], a[i[0]], -1);
                s.add(rt[j], i[1], 1);
            }
            a[i[0]] = i[1];
        } else {
            vst p = getlst(i[0] - 1), q = getlst(i[1]);
            szt l = 1, r = value.size(), x = i[2];
            while (l < r) {
                szt add = 0;
                for (szt j : q) add += s.a[s.ls[j]]; 
                for (szt j : p) add -= s.a[s.ls[j]];
                if (x <= add) {
                    r = mid;
                    for (szt &j : p) j = s.ls[j];
                    for (szt &j : q) j = s.ls[j];
                } else {
                    l = mid + 1;
                    x -= add;
                    for (szt &j : p) j = s.rs[j];
                    for (szt &j : q) j = s.rs[j];
                }
            }
            cout << value[l - 1] << "\n";
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        // cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
