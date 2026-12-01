#include "Graph/TreeDecomposition.cpp"

int main() {
    szt n, m, R, M;
    cin >> n >> m >> R >> M;
    vll a(n + 1);
    for (szt i = 1; i <= n; i++) cin >> a[i];

    TreeDecomposition t(n);

    for (szt i = 1; i < n; i++) {
        szt u, v;
        cin >> u >> v;
        t.addEdge(u, v);
    }

    t.build(a, R);

    while (m--) {
        int op, u, v, x;
        cin >> op >> u;
        if (op == 4) cout << t.querySub(u) % M << "\n";
        else {
            cin >> v;
            if (op == 3) t.addSub(u, v);
            else if (op == 2) cout << t.queryPath(u, v) % M << "\n";
            else cin >> x, t.addPath(u, v, x);
        }
    }
    return 0;
}