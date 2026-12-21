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

class AC : protected Trie {
  public:
    AC(const vector<string> &strs = {}, CharMap map = LOWERCASE_MAP) : Trie(strs, map) {}

    void build(bool add = true) {
        vst o(1, ROOT);
        assign(e.size(), fail, has);
        for (szt i = 0; i < o.size(); i++) {
            szt u = o[i];
            has[u] = eme[u].size();
            for (szt j = 0; j < map.size; j++) {
                if (szt v = e[u][j]) {
                    o.push_back(v);
                    szt x = fail[u];
                    has[u] += has[x];
                    while (x && !e[x][j]) x = fail[x];
                    if (szt f = e[x][j]; f && f != v) fail[v] = f;
                }
            }
        }

        if (add) for (szt u : o) {
            for (szt i = 0; i < map.size; i++) {
                if (!e[u][i]) e[u][i] = e[fail[u]][i];
            }
        }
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
    vst has;
};
