// Problem : P2292 [HNOI2004] L 语言 https://www.luogu.com.cn/problem/P2292
// Time    : 2026-12-17 09:35:08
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

class AC {
  public:
    AC(const vector<string> &strs = {}, CharMap map = LOWERCASE_MAP) : map(map), cnt(0) {
        newNode();
        for (auto &s : strs) insert(s);
    }

    void insert(const string &s, szt id) {
        szt cur = ROOT;
        for (char c : s) {
            szt i = map(c);
            if (!e[cur][i]) e[cur][i] = newNode(dep[cur] + 1);
            cur = e[cur][i];
        }
        eme[cur].push_back(id);
        cnt = max(cnt, id + 1);
    }

    void insert(const string &s) { insert(s, cnt); }

    void build() {
        vst o(1, ROOT);
        fail.assign(e.size(), 0);
        for (szt i = 0; i < o.size(); i++) {
            szt u = o[i];
            for (szt j = 0; j < map.size; j++) {
                if (szt v = e[u][j]; v) {
                    o.push_back(v);
                    szt x = fail[u];
                    while (x && !e[x][j]) x = fail[x];
                    if (szt f = e[x][j]; f && f != v) fail[v] = f;
                }
            }
        }
    }

    szt run(const string &s) {
        if (fail.size() != e.size()) build();
        szt cur = ROOT;
        vst ans(cnt), stroke(e.size());
        vb match(s.length());
        szt r = -1;
        for (szt j = 0; j < s.length() && r + dep[cur] + 1 >= j; j++) {
            szt i = map(s[j]);
            while (cur && !e[cur][i]) cur = fail[cur];
            if (e[cur][i]) cur = e[cur][i];
            auto check = [&] (szt cur) {
                while (cur != ROOT) {
                    if (!eme[cur].empty() && (dep[cur] == j + 1 || match[j - dep[cur]])) {
                        r = j;
                        match[j] = 1;
                        return true;
                    }
                    cur = fail[cur];
                }
                return false;
            };
            check(cur);
            stroke[cur]++;
        }
        // vst o(1, ROOT);
        // for (szt i = 0; i < o.size(); i++) {
        //     szt u = o[i];
        //     for (szt j = 0; j < map.size; j++) {
        //         if (e[u][j]) o.push_back(e[u][j]);
        //     }
        // }
        // for (szt i = o.size() - 1; ~i; i--) {
        //     szt u = o[i];
        //     for (szt j : eme[u]) ans[j] += stroke[u];
        //     stroke[fail[u]] += stroke[u];
        // }
        return r + 1;
    }
  private:
    szt newNode(szt d = 0) { return e.push_back(vst(map.size)), eme.push_back({}), dep.push_back(d), e.size() - 1; }
    
    vector<vst> e, eme;
    vst fail, dep;
    CharMap map;
    szt cnt;
    static constexpr szt ROOT = 0;
};

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    AC t;
    string s;
    while (n--) {
        cin >> s;
        t.insert(s);
    }
    while (m--) {
        cin >> s;
        cout << t.run(s) << "\n";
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
