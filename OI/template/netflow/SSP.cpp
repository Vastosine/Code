#ifndef __SSP__
#define __SSP__
#include "../init.cpp"
#include <cassert>
#include <queue>

class SSP {
  public:
    SSP(szt n = 0) : n(n), e(n) {}
    
    void clear(szt N = 0) { n = N, e.assign(N, {}), to.clear(), cap.clear(), cost.clear(); }
    void reassign() { clear(n); }
    void resize(szt N) { n = N, e.resize(n); }
    szt addEdge(szt u, szt v, szt c, ll w) { add(u, v, c, w), add(v, u, 0, -w); return to.size() - 2; }
    void eraseEdge(szt id) { cap[id] = cap[id ^ 1] = 0; }

    // Run the SSP with Dijkstra. run with scale equally when the sign(scale) are equal.
    // i.e. scale = 0 stands for ignoring cost, scale > 0 stands for finding minimum cost, and scale < 0 stands for finding maximum cost.
    // Return {-1, 0} when it has at least one negative cycle reachable from s in the graph
    pair<szt, ll> run(szt s, szt t, ll scale = 1, bool thr = true) {
        scale = scale ? scale > 0 ? 1 : -1 : 0;
        ll flow = 0, ans = 0;
        Ep = SPFA(s, scale);
        if (Ep.empty()) {
            assert(!thr && "There are negative cycle!");
            return {-1, 0};
        }
        while (true) {
            vst pre = fixedDijkstra(s, scale);
            szt lim = INF;
            if (!~pre[t]) return {flow, ans};
            for (szt v = t; v != s; v = to[pre[v] ^ 1]) lim = min(lim, cap[pre[v]]);
            auto f = [&] (szt v) {
                szt i = pre[v], u = to[i ^ 1];
                cap[i] -= lim;
                cap[i ^ 1] += lim;
                ans += (ll) lim * (Ep[u] - Ep[v] + cost[i]);
                return u;
            };
            for (szt v = t; v != s; v = f(v));
            ans += lim * (Ep[t] - Ep[s]);
            flow += lim;
        }
    }

    szt flowOn(szt id) const { return cap[id ^ 1]; }

  private:

    // return empty vector when it has reachable negative cycle
    vll SPFA(szt s, ll scale = 1) {
        queue<szt> q;
        q.push(s);
        vb in(n);
        in[s] = 1;
        vll dis(n, INF);
        vst cnt(n);
        dis[s] = 0;
        while (!q.empty()) {
            szt u = q.front();
            q.pop();
            in[u] = 0;
            for (szt i : e[u]) {
                ll nd = dis[u] + cost[i] * scale, v = to[i];
                if (cap[i] && nd < dis[v]) {
                    dis[v] = nd;
                    cnt[v] = cnt[u] + 1;
                    if (cnt[v] >= n) return {};
                    if (!in[v]) q.push(v), in[v] = 1;
                }
            }
        }
        return dis;
    }

    // run Dijkstra and return pre array.
    vst fixedDijkstra(szt s, ll scale = 1) {
        priority_queue<pair<ll, szt>> q;
        q.push({0, s});
        vll dis(n, INF);
        vb vis(n);
        vst pre(n, (szt) -1);
        dis[s] = 0;
        while (!q.empty()) {
            auto [_, u] = q.top();
            q.pop();
            if (vis[u]) continue;;
            vis[u] = 1;
            for (szt i : e[u]) {
                szt v = to[i];
                ll nd = dis[u] + Ep[u] - Ep[v] + cost[i] * scale;
                if (cap[i] && nd < dis[v]) {
                    dis[v] = nd;
                    pre[v] = i;
                    q.push({-nd, v});
                }
            }
        }
        for (szt i = 0; i < n; i++) if (dis[i] != INF) Ep[i] += dis[i];
        return pre;
    }

    void add(szt u, szt v, szt c, ll w) {
        e[u].push_back(to.size());
        to.push_back(v);
        cap.push_back(c);
        cost.push_back(w);
    }

    szt n;
    vector<vst> e;
    vst cap, to;
    vll cost, Ep;
};

#endif