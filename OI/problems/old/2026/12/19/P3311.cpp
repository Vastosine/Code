// Problem : P3311 [SDOI2014] 数数 https://www.luogu.com.cn/problem/P3311
// Time    : 2026-12-19 20:27:23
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
void init() {}

struct CharMap {
    int (*map)(char);
    szt size;
    CharMap(int (*map)(char), szt size) : map(map), size(size) {}
    szt operator()(char c) const { return map(c); }
};
const CharMap LOWERCASE_MAP = CharMap([](char c) { return c - 'a'; }, 26);
const CharMap UPPERCASE_MAP = CharMap([](char c) { return c - 'A'; }, 26);
const CharMap ALL_MAP = CharMap([](char c) { return (int) c; }, 256);
const CharMap BIN_MAP = CharMap([](char c) { return (int) c - '0'; }, 2);
const CharMap DIG_MAP = CharMap([](char c) { return (int) c - '0'; }, 10);

class Trie {
  public:
    Trie(const vector<string> &strs = {}, CharMap map = LOWERCASE_MAP) : map(map), cnt(0) {
        newNode();
        for (auto &s : strs) insert(s);
    }

    void insert(const string &s, szt id) {
        cnt = max(cnt, id + 1);

        szt cur = ROOT;
        for (char c : s) {
            szt i = map(c);
            if (!e[cur][i]) e[cur][i] = newNode();
            cur = e[cur][i];
        }
        eme[cur].push_back(id);
    }

    void insert(const string &s) { insert(s, cnt); }

    const vst &find(const string &s) const {
        szt cur = ROOT;
        for (char c : s) {
            szt i = map(c);
            if (!e[cur][i]) return eme[ROOT];
            cur = e[cur][i];
        }
        return eme[cur];
    }

  protected:
    szt newNode() { return e.push_back(vst(map.size)), eme.push_back({}), e.size() - 1; }
    
    vector<vst> e, eme;
    CharMap map;
    szt cnt;
    static constexpr szt ROOT = 0;
};

class AC : protected Trie {
  public:
    AC(const vector<string> &strs = {}, CharMap map = LOWERCASE_MAP) : Trie(strs, map) {}

    vst build() {
        vst o(1, ROOT);
        assign(e.size(), fail, has);
        for (szt i = 0; i < o.size(); i++) {
            szt u = o[i];
            has[u] = !eme[u].empty();
            for (szt j = 0; j < map.size; j++) {
                if (szt v = e[u][j]; v) {
                    o.push_back(v);
                    szt x = fail[u];
                    has[u] = has[u] || has[x];
                    while (x && !e[x][j]) x = fail[x];
                    if (szt f = e[x][j]; f && f != v) fail[v] = f;
                }
            }
        }
        return o;
    }

    vst run(const string &s) { return run(vector<string>{s}); }

    vst run(const vector<string> &ss) {
        if (fail.size() != e.size()) build();
        vst ans(cnt), stroke(e.size());
        for (auto &s : ss) {
            szt cur = ROOT;
            for (char c : s) {
                szt i = map(c);
                while (cur && !e[cur][i]) cur = fail[cur];
                if (e[cur][i]) cur = e[cur][i];
                stroke[cur]++;
            }
        }
        vst o(1, ROOT);
        for (szt i = 0; i < o.size(); i++) {
            szt u = o[i];
            for (szt j = 0; j < map.size; j++) {
                if (e[u][j]) o.push_back(e[u][j]);
            }
        }
        for (szt i = o.size() - 1; ~i; i--) {
            szt u = o[i];
            for (szt j : eme[u]) ans[j] += stroke[u];
            stroke[fail[u]] += stroke[u];
        }
        return ans;
    }
  protected:
    vst fail;
    vb has;
};

const szt M = 1e9 + 7;

struct A : AC {
    A(const vector<string> &s, const CharMap &map) : AC(s, map) {}
    
    void build() {
        vst o = AC::build();
        for (szt u : o) {
            for (szt i = 0; i < map.size; i++) {
                if (!e[u][i]) e[u][i] = e[fail[u]][i];
            }
        }
    }


    szt run(const string &s) {
        build();
        szt n = s.length(), m = e.size();
        vector<vst> ini(m, vst(4));
        vector<vector<vst>> f(2, ini);
        f[0][0][1] = 1;
        for (szt i = 0; i < n; i++) {
            f[!(i & 1)] = ini;
            for (szt j = 0; j < m; j++) {
                for (szt t = 0; t < 4; t++) if (f[i & 1][j][t]) {
                    for (int x = 0; x <= (t & 1 ? s[i] - '0' : 9); x++) {
                        if (szt v = e[j][x], nt = ((t & 1) && s[i] - '0' == x) | (2 * ((t & 2) || x)); !has[v] || !(nt & 2)) 
                            (f[!(i & 1)][v * (nt >> 1)][nt] += f[i & 1][j][t]) %= M;
                    }
                }
            }
        }
        szt ans = 0;
        for (auto &i : f[n & 1]) {
            for (auto &j : i) {
                (ans += j) %= M;
            }
        }
        return (ans - 1 + M) % M;
    }
};

auto Main(int = 0) {
    szt m;
    string n;
    cin >> n >> m;
    vector<string> s(m);
    cin >> s;
    A a(s, DIG_MAP);
    return a.run(n);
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
