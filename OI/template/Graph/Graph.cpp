#ifndef VAS_GRAPH
#define VAS_GRAPH

#include "../init.cpp"
#include <queue>

namespace Vas {

struct Edge {
	szt v;
	ll w;
	operator szt() const { return v; }
};

template<typename E = Edge>
class Graph {
  public:
	// 0-index for Vertice (only n - 1 Vertice)
	Graph(szt n = 0) : n(n), head(n, -1) {}
	Graph(szt n, szt reserveSize) : Graph(n) { reserve(reserveSize); }

	void reserve(szt N) {
		nxt.reserve(N);
		e.reserve(N);
	}

	void resize(szt N) { Max(n, N); head.resize(n, -1); }

	void reset(szt N) {
		n = N;
		if (N) head.assign(N, -1);
		else head.clear();
		nxt.clear();
		e.clear();
	}
	
	void clear() { reset(0); }

	struct iterator {
		szt cur;
		Graph *g;

		iterator &operator++() { return cur = ~cur ? g->nxt[cur] : cur, *this; }
		iterator operator++(int) { iterator tmp = *this; ++*this; return tmp; }
		iterator begin() const { return *this; }
		iterator end() const { return {(szt) -1, g}; }
		E &operator*() { return g->e[cur]; }
		const E &operator*() const { return g->e[cur]; }
		bool operator==(const iterator &) const = default;
	};

	struct const_iterator {
		szt cur;
		const Graph *g;

		const_iterator &operator++() { return cur = ~cur ? g->nxt[cur] : cur, *this; }
		const_iterator operator++(int) { const_iterator tmp = *this; ++*this; return tmp; }
		const_iterator begin() const { return *this; }
		const_iterator end() const { return {(szt) -1, g}; }
		const E &operator*() const { return g->e[cur]; }
		bool operator==(const const_iterator &) const = default;
	};

	iterator getIt(szt x) { return {x, this}; }
	const_iterator getIt(szt x) const { return {x, this}; }

	[[nodiscard]] const_iterator operator[](szt x) const { return getIt(head[x]); }
	[[nodiscard]] iterator operator[](szt x) { return getIt(head[x]); }

	// Add Directed Edge
	iterator addEdge(szt u, szt v, ll W = 1) {
		nxt.push_back(head[u]);
		e.push_back({v, W});
		return getIt(head[u] = nxt.size() - 1);
	}

	// Add Undirected Edge
	pair<iterator, iterator> addUDEdge(szt u, szt v, ll W = 1) {
		return { addEdge(u, v, W), addEdge(v, u, W) };
	}


	// Extra Functions
	vll Dijkstra(szt s) const;
	vector<vll> Dijkstra() const;
	vector<vll> Floyd() const;
	pair<bool, vll> SPFA(szt s) const;
	pair<bool, vector<vll>> JohnsonDijkstra();
	pair<bool, vector<vll>> JohnsonDijkstra() const;

  private:

	szt n;
	vst head;
	vst nxt;
	vector<E> e;
};

template<typename E>
vll Graph<E>::Dijkstra(szt s) const {
	vb vis(n, 0);
    vll dis(n, INF);
    dis[s] = 0;
    priority_queue<pair<ll, szt>> q;
    q.push({0, s});
    while (!q.empty()) {
        szt u = q.top().second;
        q.pop();
        if (vis[u]) continue;
        vis[u] = 1;
        for (auto &[v, w] : (*this)[u]) {
            if (ll nd = w + dis[u]; nd < dis[v]) {
                dis[v] = nd;
                q.push({-nd, v});
            }
        }
    }
    return dis;
}

template<typename E>
vector<vll> Graph<E>::Dijkstra() const {
	vector<vll> dis(n);
	for (szt i = 0; i < n; i++) dis[i] = Dijkstra(i);
	return dis;
}

template<typename E>
vector<vll> Graph<E>::Floyd() const {
	vector<vll> dis(n, vll(n, INF));
	for (szt u = 0; u < n; u++) {
		dis[u][u] = 0;
		for (auto &[v, w] : (*this)[u]) {
			Min(dis[u][v], w);
		}
	}
	for (szt k = 0; k < n; k++) {
		for (szt u = 0; u < n; u++) {
			for (szt v = 0; v < n; v++) {
				Min(dis[u][v], dis[u][k] + dis[k][v]);
			}
		}
	}
	return dis;
}

template<typename E>
pair<bool, vll> Graph<E>::SPFA(szt s) const {
	vb inq(n, 0);
    vll dis(n, INF);
	queue<szt> q;
	vst cnt(n);
	q.push(s), inq[s] = 1, dis[s] = 0;
	while (!q.empty()) {
		szt u = q.front();
		q.pop();
		inq[u] = 0;
		for (auto &[v, w] : (*this)[u]) {
			if (ll nd = dis[u] + w; nd < dis[v]) {
				dis[v] = nd;
				cnt[v] = cnt[u] + 1;
				if (cnt[v] >= n) return {0, {}};
				if (!inq[v]) q.push(v), inq[v] = 1;
			}
		}
	}
    return {1, dis};
}

template<typename E>
pair<bool, vector<vll>> Graph<E>::JohnsonDijkstra() {
	szt N = n;
	resize(n + 1);
	for (szt i = 0; i < N; i++) addEdge(N, i, 0);
	auto [allow, Ep] = SPFA(N);
	if (!allow) return {0, {}};
	for (szt u = 0; u < N; u++) {
		for (auto &[v, w] : (*this)[u]) {
			w += Ep[u] - Ep[v];
		}
	}
	vector<vll> dis(N);
	for (szt i = 0; i < N; i++) dis[i] = Dijkstra(i);
	for (szt u = 0; u < N; u++) {
		for (szt v = 0; v < N; v++) if (dis[u][v] != INF) dis[u][v] -= Ep[u] - Ep[v];
		for (auto &[v, w] : (*this)[u]) {
			w -= Ep[u] - Ep[v];
		}
	}
	n--;
	for (szt i = 0; i < N; i++) nxt.pop_back(), e.pop_back();
	head.pop_back();
	return {1, dis};
}

template<typename E>
pair<bool, vector<vll>> Graph<E>::JohnsonDijkstra() const {
	return Graph(*this).JohnsonDijkstra();
}

}

#endif

// test
int main() {
	Vas::Graph g(5);
	g.addUDEdge(1, 2, 3);
	g.addUDEdge(1, 3, 7);
	g.addUDEdge(2, 3);
	g.addUDEdge(2, 4);
	for (szt u = 0; u < 5; u++) {
		for (auto &&[v, w] : g[u]) {
			cout << u << " " << v << " " << w << "\n";
		}
	}
	cout << "\n";
	for (szt u = 0; u < 5; u++) {
		for (szt v : g[u]) {
			cout << u << " " << v << "\n";
		}
	}
	cout << "\n";
	cout << g.Dijkstra(1) << "\n\n";
	cout << g.Dijkstra() << "\n\n";
	g.addEdge(3, 4, -2);
	cout << g.Floyd() << "\n\n";
	cout << g.SPFA(1).second << "\n\n";
	const auto p = g;
	cout << p.JohnsonDijkstra().second << "\n\n";

} 