// Problem : P2444 [POI 2000 R1] 病毒 https://www.luogu.com.cn/problem/P2444
// Time    : 2026-12-18 20:27:44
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

class Trie {
  public:
    Trie(const vector<string> &strs = {}, CharMap map = LOWERCASE_MAP) : map(map), cnt(0) {
        newNode();
        for (auto &s : strs) insert(s);
    }

    void insert(const string &s, szt id) {
        szt cur = ROOT;
        for (char c : s) {
            szt i = map(c);
            if (!e[cur][i]) e[cur][i] = newNode();
            cur = e[cur][i];
        }
        eme[cur].push_back(id);
        cnt = max(cnt, id + 1);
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

class AC : Trie {
  public:
    AC(const vector<string> &strs = {}, CharMap map = LOWERCASE_MAP) : Trie(strs, map) {}

    void build() {
        vst o(1, ROOT);
        assign(e.size(), fail, has);
        for (szt i = 0; i < o.size(); i++) {
            szt u = o[i];
            if (!eme[u].empty()) has[u] = 1;
            for (szt j = 0; j < map.size; j++) {
                if (szt v = e[u][j]; v) {
                    if (has[u]) has[v] = 1;
                    o.push_back(v);
                    szt x = fail[u];
                    vst lst = {u, x};
                    while (x && !e[x][j]) x = fail[x], lst.push_back(x);
                    if (szt f = e[x][j]; f && f != v) fail[v] = f;
                    while (x) x = fail[x], lst.push_back(x);
                    for (szt k = lst.size() - 1; k; k--) {
                        if (has[lst[k]]) has[lst[k - 1]] = 1;
                    }
                }
            }
        }
    }

    bool dfs(szt u = ROOT) {
        if (has[u]) return false;
        if (in[u])
            return true;
        if (vis[u]) return false;
        vis[u] = in[u] = 1;
        for (szt j = 0; j < 2; j++) {
            if (szt v = e[u][j]) {
                if (dfs(v)) return true;
            } else {
                szt cur = u;
                while (cur && !(e[cur][j])) 
                    cur = fail[cur];
                if (dfs(e[cur][j])) return true;
            }
        }
        in[u] = 0;
        return false;
    }

    bool find() {
        build();
        assign(e.size(), vis, in);
        return dfs();
    }
  private:
    vst fail;
    vb vis, in, has;
};

auto Main(int = 0) {
    szt n;
    cin >> n;
    vector<string> s(n);
    cin >> s;
    AC a(s, BIN_MAP);
    return a.find();
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NIE", "TAK"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        // cout << ans << "\n";
        cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
