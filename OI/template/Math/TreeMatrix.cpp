#include "NumberTheory/qpow.cpp"

template<typename Matrix>
ll det(Matrix a, ll M = 1e9 + 7) {
    szt n = a.size();
    ll res = 1;
    for (szt i = 0; i < n; i++) {
        szt tr = i;
        while (tr < n && !a[tr][i]) tr++;
        if (tr == n) return 0;
        if (i != tr) swap(a[i], a[tr]), res = -res;
        if (a[i][i] != 1) {
            (res *= a[i][i]) %= M;
            ll iv = inv(a[i][i]);
            for (szt j = i; j < n; j++) (a[i][j] *= iv) %= M;
        }
        for (szt j = i + 1; j < n; j++) if (a[j][i]) {
            for (szt k = n - 1; k + 1 > i; k--) {
                (a[j][k] -= a[j][i] * a[i][k] % M) %= M;
            }
        }
    }
    return (res % M + M) % M;
}

template<typename ES>
ll MatrixTree(const ES &e, szt s = 1, bool toLeave = 1, szt index = 1, ll M = 1e9 + 7) {
    szt n = e.size() - index;
    vst map(e.size(), -1);
    vector<vll> mat(n - 1, vll(n - 1));
    for (szt i = index, c = 0; i < e.size(); i++) {
        if (i != s) map[i] = c++;
    }
    auto add = [&] (szt u, szt v, ll w) {
        if (!toLeave) swap(u, v);
        if (~v) {
            (mat[v][v] += w) %= M;
            if (~u) (mat[u][v] -= w) %= M;
        }
    };
    for (szt u = index; u < e.size(); u++) {
        for (auto &[v, w] : e[u]) {
            add(map[u], map[v], w);
        }
    }
    return det(mat, M);
}

int main() {
    szt n, m, k;
    cin >> n >> m >> k;
    vector<vector<pst>> e(n + 1);
    while (m--) {
        szt u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        if (!k) e[v].push_back({u, w});
    }
    cout << MatrixTree(e);
}
