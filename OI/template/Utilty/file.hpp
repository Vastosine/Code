#include "../init.cpp"

vst Z(const string &s) {
    szt n = s.length();
    vst f(n);
    f[0] = n;
    for (szt i = 1, c = 0, r = 0; i < n; i++) {
        szt x = i < r ? min(f[i - c], r - i) : 0;
        while (i + x < n && s[x] == s[i + x]) x++;
        f[i] = x;
        if (i + x > r) r = i + x, c = i;
    }
    return f;
}

pair<vst, vst> LCP(const string s, const string t) {
    vst z = Z(t + '\0' + s);
    z[0] = t.size();
    return {vst(z.begin(), z.begin() + t.size()), vst(z.begin() + t.size() + 1, z.end())};
}

int main() {
    string a, b;
    cin >> a >> b;
    auto [z, l] = LCP(a, b);
    szt res = 0, ans = 0;
    for (szt i = 0; i < b.size(); i++) res ^= (i + 1) * (z[i] + 1);
    for (szt i = 0; i < a.size(); i++) ans ^= (i + 1) * (l[i] + 1);
    cout << res << "\n" << ans << "\n";
}