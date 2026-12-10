// Problem : P4929 【模板】舞蹈链（DLX） https://www.luogu.com.cn/problem/P4929
// Time    : 2026-12-09 13:07:06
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

class DLX {
  public:
    DLX(szt n, szt m) : first(n + 1) {
        assign(m + 1, L, R, U, D, row, col, siz);
        for (szt i = 0; i <= m; i++) {
            U[i] = D[i] = i;
            L[i] = (i + m) % (m + 1), R[i] = (i + 1) % (m + 1);
        }
    }

    template<typename T>
    DLX(szt n, szt m, T &&a, bool index_1 = false) : DLX(n, m) {
        for (szt i = 1; i <= n; i++) {
            for (szt j = 1; j <= m; j++) {
                if (a[i - !index_1][j - !index_1]) insert(i, j);
            }
        }
    }

    void insert(szt r, szt c) {
        szt cur = newNode();
        row[cur] = r, col[cur] = c, siz[c]++;
        D[U[cur] = c] = U[D[cur] = D[c]] = cur;
        if (!first[r]) first[r] = L[cur] = R[cur] = cur;
        else {
            R[L[cur] = first[r]] = L[R[cur] = R[first[r]]] =cur;
        }
    }

    void remove(szt c) {
        L[R[c]] = L[c], R[L[c]] = R[c];
        for (szt r = D[c]; r != c; r = D[r]) {
            for (szt x = R[r]; x != r; x = R[x]) {
                U[D[x]] = U[x], D[U[x]] = D[x];
                siz[col[x]]--;
            }
        }
    }

    void recover(szt c) {
        L[R[c]] = c, R[L[c]] = c;
        for (szt r = U[c]; r != c; r = U[r]) {
            for (szt x = L[r]; x != r; x = L[x]) {
                U[D[x]] = x, D[U[x]] = x;
                siz[col[x]]++;
            }
        }
    }

    pair<bool, vst> dance() {
        return {__dance(), ans};
    }
  private:
    bool __dance() {
        if (!R[0]) return true;
        szt c = R[0];
        for (szt i = c; i; i = R[i]) if (siz[i] < siz[c]) c = i;
        remove(c);
        for (szt i = D[c]; i != c; i = D[i]) {
            ans.push_back(row[i]);
            for (szt j = R[i]; j != i; j = R[j]) remove(col[j]);
            if (__dance()) return true;
            for (szt j = L[i]; j != i; j = L[j]) recover(col[j]);
            ans.pop_back();
        }
        recover(c);
        return false;
    }

    szt newNode() {
        for (vst *p : {&L, &R, &U, &D, &row, &col}) {
            p->push_back(0);
        }
        return L.size() - 1;
    }
    
    vst L, R, U, D, row, col, siz, first, ans;
};

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vector<vst> a(n, vst(m));
    cin >> a;
    auto [u, v] = DLX(n, m, a).dance();
    if (u) cout << v;
    else cout << "No Solution!";
    return 0;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
