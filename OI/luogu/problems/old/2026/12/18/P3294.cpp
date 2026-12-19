// Problem : P3294 [SCOI2016] 背单词 https://www.luogu.com.cn/problem/P3294
// Time    : 2026-12-18 10:57:51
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

  protected:
    szt newNode() { return e.push_back(vst(map.size)), eme.push_back({}), e.size() - 1; }
    
    vector<vst> e, eme;
    CharMap map;
    szt cnt;
    static constexpr szt ROOT = 0;
};

class T : public Trie {
  public:

	ll f(const string &s) {
        szt cur = ROOT;
		ll res = -1;
        for (char c : s) {
			for (ll i : eme[cur]) Max(res, i);
            szt i = map(c);
            cur = e[cur][i];
        }
		return res;
	}
};

szt f(vector<string> &s, const vst &order) {
	szt ans = 0;
	T t;
	szt n = order.size();
	for (szt i = 0; i < n; i++) {
		szt u = order[i];
		t.insert(s[u], i);
	}
	for (szt i = 0; i < n; i++) {
		szt u = order[i];
		ll x = t.f(s[u]);
		ans += x > (ll) i ? n * n : i - x;
	}
	return ans;
}

struct TR : Trie {
    TR(const vector<string> &strs = {}, CharMap map = LOWERCASE_MAP) : Trie(strs, map), siz(1) {}
    
    vst build() const {
        szt n = e.size();
        vst sub(cnt, -1), fa(n), top(n, -1), o(1, ROOT);
        for (szt i = 0; i < o.size(); i++) {
            szt u = o[i];
            if (eme[u].size()) sub[top[u] = eme[u][0]] = top[fa[u]];
            else top[u] = top[fa[u]];
            for (szt j = 0; j < map.size; j++) {
                if (szt v = e[u][j]) {
                    fa[v] = u;
                    o.push_back(v);
                }
            }
        }
        return sub;
    }

    const vst &sort(szt cur = ROOT) {
        build();
        if (cur == ROOT) res.clear();
        for (szt i : eme[cur]) res.push_back(i);
        vector<pst> a;
        for (szt i = 0; i < map.size; i++) {
            if (szt v = e[cur][i]) {
                a.push_back({siz[v], v});
            }
        }
        Sort(a);
        for (auto &[sz, v] : a) {
            sort(v);
        }
        return res;
    }

    vst siz, res;
};

auto Main(int = 0) {
	szt n;
	cin >> n;
	vector<string> s(n);
	cin >> s;
	TR a;
	for (auto &i : s) Reverse(i);
    for (szt i = 0; i < n; i++) {
        a.insert(s[i], i);
    }
    vst fa = a.build();
    vector<vst> e(n + 1);
    for (szt i = 0; i < n; i++) {
        if (!~fa[i]) fa[i] = n;
        e[fa[i]].push_back(i);
    }
    vst o(1, n), siz(n + 1);
    for (szt i = 0; i < o.size(); i++) {
        szt u = o[i];
        for (szt v : e[u]) {
            o.push_back(v);
        }
    }
    Reverse(o);
    for (szt u : o) {
        siz[u]++;
        if (u < n) siz[fa[u]] += siz[u];
    }
    vst res;
    auto dfs = [&] (auto &&f, szt u) -> void {
        if (u != n) res.push_back(u);
        Sort(e[u], [&] (auto &&x, auto &&y) { return siz[x] < siz[y]; });
        for (szt v : e[u]) f(f, v);
    };
    dfs(dfs, n);
    // cerr << res << "\n";
    szt ans = 0;
    vst rnk(n + 1);
    for (szt i = 0; i < n; i++) {
        rnk[res[i]] = i;
    }
    rnk[n] = -1;
    for (szt u : o) {
        if (u != n) {
            ans += rnk[u] - rnk[fa[u]];
        }
    }
	return ans;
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
