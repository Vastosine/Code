#include "../init.cpp"

vst Manacher(const string &s) {
    szt m = s.length();
    string t(m * 2 + 1, '#');
    for (szt i = 0; i < m; i++) {
        t[i * 2 + 1] = s[i];
    }
    szt n = t.length();
    vst f(n);
    for (szt i = 0, c = 0, r = 0; i < n; i++) {
        szt x = i < r ? min(f[c * 2 - i], r - i) : 1;
        while (i >= x && i + x < n && t[i - x] == t[i + x]) x++;
        f[i] = x;
        if (i + x > r) r = i + x, c = i;
    }
    return f;
}