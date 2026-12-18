#include "Trie.cpp"

class AC : Trie {
  public:
    AC(const vector<string> &strs = {}, CharMap map = LOWERCASE_MAP) : Trie(strs, map) {}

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
    vst fail;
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