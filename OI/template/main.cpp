#include "netflow/SSP.cpp"

int main() {
    szt n, m, s, t;
    cin >> n >> m >> s >> t;
    SSP g(n + 1);
    while (m--) {
        szt u, v;
        ll c, w;
        cin >> u >> v >> c >> w;
        g.addEdge(u, v, c, w);
    }
    auto [u, v] = g.run(s, t);
    cout << u << " " << v;
}