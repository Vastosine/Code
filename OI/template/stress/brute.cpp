#include "../init.cpp"
#include <algorithm>

void init() {}

auto Main(int = 0) {
    szt n, m;
    cin >> n >> m;
    vst a;
    vector<vst> e;
    assign(n + 1, a, e);
    szt mx = 0;
    for (szt i = 1; i <= n; i++) cin >> a[i], Max(mx, a[i]);
    while (m--) {
        szt u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    szt t = 0;
    while (*min_element(a.begin() + 1, a.end()) != mx) {
        t++;
        vb add(n + 1);
        for (szt u = 1; u <= n; u++) {
            for (szt v : e[u]) {
                if (a[v] > a[u]) {
                    add[u] = 1;
                    break;
                }
            }
        }
        for (szt u = 1; u <= n; u++) a[u] += add[u];
    }
    return t;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
