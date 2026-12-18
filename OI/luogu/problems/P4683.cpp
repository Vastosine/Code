// Problem : P4683 [IOI 2008] Type Printer https://www.luogu.com.cn/problem/P4683
// Time    : 2026-12-18 15:26:02
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std; typedef long long ll; typedef vector<bool> vb; typedef vector<int> vi; typedef vector<ll> vll; typedef pair<int, int> pii; typedef pair<ll, ll> pll;
typedef unsigned int szt; typedef vector<szt> vst; typedef pair<szt, szt> pst;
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
        e.reserve(1.1e5);
        eme.reserve(1.1e5);
        for (auto &s : strs) insert(s);
    }

    void insert(const string &s, szt id) {
        szt cur = ROOT;
        for (char c : s) {
            szt i = map(c);
            if (!e[cur][i]) e[cur][i] = newNode();
            cur = e[cur][i];
        }
        eme[cur]++;
        cnt = max(cnt, id + 1);
    }

    void insert(const string &s) { insert(s, cnt); }


  protected:
    szt newNode() { return e.push_back(vst(map.size)), eme.push_back({}), e.size() - 1; }
    
    vector<vst> e;
    vst eme;
    CharMap map;
    szt cnt;
    static constexpr szt ROOT = 0;
};

struct T : Trie {
    T(const vector<string> &s = {}) : Trie(s) {}

    void build() {
        assign(e.size(), mxd);
        vst o(1, 0);
        o.reserve(e.size());
        for (szt i = 0; i < o.size(); i++) {
            szt u = o[i];
            for (szt j = 0; j < map.size; j++) {
                if (szt v = e[u][j]) {
                    mxd[v] = mxd[u] + 1;
                    o.push_back(v);
                }
            }
        }
    }

    void dfs(szt u = ROOT) {
        for (szt i = 0; i < eme[u]; i++) ans += 'P';
        szt hs = -1;
        for (szt j = 0; j < map.size; j++) {
            if (szt v = e[u][j]) {
                Max(mxd[u], mxd[v]);
                if (!~hs || mxd[v] > mxd[e[u][hs]]) {
                    hs = j;
                }
            }
        }
        for (szt i = 0; i < map.size; i++) {
            if (szt v = e[u][i]; v && i != hs) {
                ans += i + 'a';
                dfs(v);
            }
        }
        if (~hs) {
            ans += hs + 'a';
            dfs(e[u][hs]);
        }
        ans += '-';
    }

    vst mxd;
    string ans;
};

auto Main(int = 0) {
    szt n;
    cin >> n;
    string s;
    T a;
    while (n--) {
        cin >> s;
        a.insert(s);
    }
    a.build();
    a.dfs();
    string &res = a.ans;
    while (res.back() == '-') res.pop_back();
    cout << res.size() << "\n";
    for (char i : res) cout << i << "\n";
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
