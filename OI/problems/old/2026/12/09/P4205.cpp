// Problem : P4205 [NOI2005] 智慧珠游戏 https://www.luogu.com.cn/problem/P4205
// Time    : 2026-10-09 16:44:42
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
template<typename T> void Reverse(T &&a) { reverse(a.begin(), a.end()); }
template<typename T, typename C> void Sort(vector<T> &a, C cmp) { sort(a.begin(), a.end(), cmp); }
template<typename T> void Unique(vector<T> &a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }

const vector<vector<string>> pattern = {
    {
        "**",
        "* "
    },
    {
        "****",
    },
    {
        "***",
        "*  "
    },
    {
        "**",
        "**"
    },
    {
        "*  ",
        "*  ",
        "***"
    },
    {
        "****",
        " *  "
    },
    {
        "***",
        "* *"
    },
    {
        "***",
        "** "
    },
    {
        "*** ",
        "  **"
    },
    {
        " * ",
        "***",
        " * "
    },
    {
        "*  ",
        "** ",
        " **"
    },
    {
        "****",
        "*   "
    },
};

vector<vector<vector<string>>> pset;

void init() {
    auto reverseX = [&] (auto &&a) {
        Reverse(a);
    };
    auto reverseY = [&] (auto &&a) {
        for (auto &&i : a) Reverse(i);
    };
    auto reverseXY = [&] (auto &&a) {
        auto b = a;
        szt n = a.size(), m = a[0].size();
        a.assign(m, string(n, 0));
        for (szt i = 0; i < n; i++) {
            for (szt j = 0; j < m; j++) {
                a[j][i] = b[i][j];
            }
        }
    };
    for (auto i : pattern) {
        set<vector<string>> s;
        s.insert(i);
        reverseX(i);
        s.insert(i);
        reverseY(i);
        s.insert(i);
        reverseX(i);
        s.insert(i);

        reverseXY(i);
        s.insert(i);
        reverseX(i);
        s.insert(i);
        reverseY(i);
        s.insert(i);
        reverseX(i);
        s.insert(i);
        pset.push_back({s.begin(), s.end()});
    }
}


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
    vector<string> ini(10);
    cin >> ini;
    szt cnt = 0;
    vector<vst> map(15, vst(15, -1));
    vb vis(pattern.size());
    for (szt i = 0; i < 10; i++) {
        for (szt j = 0; j <= i; j++) {
            if (ini[i][j] == '.') map[i][j] = cnt++;
            else vis[ini[i][j] - 'A'] = 1;
        }
    }
    struct P {
        vector<string> *p;
        szt x, y;
        char c;
    };
    vector<P> pmap;
    auto check = [&] (auto &&pt, szt x, szt y) {
        for (szt dx = 0; dx < pt.size(); dx++) {
            for (szt dy = 0; dy < pt[dx].size(); dy++) {
                if (pt[dx][dy] == '*' && !~map[x + dx][y + dy]) return false;
            }
        }
        return true;
    };
    vector<vb> a;
    auto add = [&] (auto &&pt, szt x, szt y, szt id) {
        for (szt dx = 0; dx < pt.size(); dx++) {
            for (szt dy = 0; dy < pt[dx].size(); dy++) {
                if (pt[dx][dy] == '*') a[id][map[x + dx][y + dy]] = 1;
            }
        }
    };
    auto apply = [&] (auto &&pt, szt x, szt y, char c) {
        for (szt dx = 0; dx < pt.size(); dx++) {
            for (szt dy = 0; dy < pt[dx].size(); dy++) {
                if (pt[dx][dy] == '*') ini[x + dx][y + dy] = c;
            }
        }
    };
    for (szt i = 0; i < pattern.size(); i++) {
        if (!vis[i]) for (szt j = 0; j < pset[i].size(); j++) {
            auto &pt = pset[i][j];
            for (szt x = 0; x < 10; x++) {
                for (szt y = 0; y <= x; y++) {
                    if (!check(pt, x, y)) continue;
                    szt id = pmap.size();
                    pmap.push_back({&pset[i][j], x, y, (char) (i + 'A')});
                    a.push_back(vb(cnt + pattern.size()));
                    add(pt, x, y, id);
                    a[id][i + cnt] = 1;
                }
            }
        }
    }
    DLX dlx(pmap.size(), cnt + pattern.size(), a);
    for (szt i = 0; i < 10; i++) {
        for (szt j = 0; j <= i; j++) {
            if (ini[i][j] != '.') {
                dlx.remove(cnt + ini[i][j] - 'A' + 1);
            }
        }
    }
    auto [u, v] = dlx.dance();
    if (!u) return cout << "No solution", 0;
    for (auto &i : v) {
        auto &[p, x, y, c] = pmap[i - 1];
        apply(*p, x, y, c);
    }
    for (auto &i : ini) {
        cout << i << "\n";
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
