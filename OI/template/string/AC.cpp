#include "../init.cpp"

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
            if (!e[cur][i]) e[cur][i] = newNode();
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

    vst run(const string &s) {
        if (fail.size() != e.size()) build();
        szt cur = ROOT;
        vst ans(cnt), stroke(e.size());
        for (char c : s) {
            szt i = map(c);
            while (cur && !e[cur][i]) cur = fail[cur];
            if (e[cur][i]) cur = e[cur][i];
            stroke[cur]++;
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
  private:
    szt newNode() { return e.push_back(vst(map.size)), eme.push_back({}), e.size() - 1; }
    
    vector<vst> e, eme;
    vst fail;
    CharMap map;
    szt cnt;
    static constexpr szt ROOT = 0;
};

int main() {
    szt n;
    cin >> n;
    vector<string> t(n);
    for (auto &i : t) cin >> i;
    string s;
    cin >> s;
    AC a(t);
    // a.build();
    vst ans = a.run(s);
    for (auto i : ans) cout << i << "\n";
    // szt res = 0;
    // for (auto i : ans) res += !!i;
    // cout << res;
}