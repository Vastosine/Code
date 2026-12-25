// Problem : P4551 最长异或路径 https://www.luogu.com.cn/problem/P4551
// Time    : 2026-12-18 13:41:46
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

    bool hasPre(const string &s) {
        szt cur = ROOT;
        for (char c : s) {
            szt i = map(c);
            if (!e[cur][i]) return false;
            cur = e[cur][i];
        }
        return true;
    }

  protected:
    szt newNode() { return e.push_back(vst(map.size)), eme.push_back({}), e.size() - 1; }
    
    vector<vst> e, eme;
    CharMap map;
    szt cnt;
    static constexpr szt ROOT = 0;
};

string toBinString(szt x) {
    string s;
    while (x) {
        s += (x & 1) + '0';
        x >>= 1;
    }
    Reverse(s);
    // if (s.empty()) s += '0';
    return string(32 - s.size(), '0') + s;
}

szt greaterBin(szt x) {
    x--;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    return x + 1;
}

szt solve(const vst &a) {
    Trie t({}, BIN_MAP);
    for (szt i : a) t.insert(toBinString(i));
    szt y = greaterBin(a.back() + 1) >> 1, x = y;
    auto check = [&] (szt x) {
        if (x <= a.back()) return true;
        for (szt p : a) {
            if (t.hasPre(toBinString((p ^ x)).substr(0, 32 - __lg(y)))) return true;
        }
        return false;
    };
    do {
        if (check(x | y)) x |= y;
    } while (y >>= 1);
    return x;
}

auto Main(int = 0) {
    szt n;
    cin >> n;
    vector<vector<pst>> e(n + 1);
    for (szt i = 1; i < n; i++) {
        szt u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }
    vst s(n + 1, -1), o(1, 1);
    s[1] = 0;
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        for (auto &[v, w] : e[u]) {
            if (!~s[v]) {
                s[v] = s[u] ^ w;
                o.push_back(v);
            }
        }
    }
    s.erase(s.begin());
    Unique(s);
    // for (szt i : s) {
    //     for (szt j : s) {
    //         Max(ans, i ^ j);
    //     }
    // }
    return solve(s);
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
