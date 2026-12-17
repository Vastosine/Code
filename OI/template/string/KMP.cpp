#include "../init.cpp"

vst getPi(const string &s) {
    szt n = s.length();
    vst pi(n);
    for (szt i = 1, x = 0; i < n; i++) {
        while (x && s[x] != s[i]) x = pi[x - 1];
        pi[i] = x + (s[x] == s[i]);
    }
    return pi;
}

vst KMP(const string &s, const string &t) {
    szt n = s.length(), m = t.length();
    vst nxt = getPi(t);
    vst ans;
    for (szt i = 0, j = 0; i < n; i++) {
        while (j && s[i] != t[j]) j = nxt[j - 1];
        if (s[i] == t[j]) j++;
        if (j == m) j = nxt[j - 1], ans.push_back(i - m + 1);
    }
    return ans;
}

int main() {
    string s, t;
    cin >> s >> t;
    vst nxt = getPi(t);
    vst ans = KMP(s, t);
    for (int i : ans) cout << i + 1 << "\n";
    for (int i : nxt) cout << i << " ";
} 