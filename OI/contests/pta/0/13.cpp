// Problem : $name$ $url$
// Time    : $date$ $time$
#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std; typedef long long ll; typedef vector<bool> vb; typedef vector<int> vi; typedef vector<ll> vll; typedef pair<int, int> pii; typedef pair<ll, ll> pll;
typedef unsigned long long szt; typedef vector<szt> vst; typedef pair<szt, szt> pst;
[[maybe_unused]] const ll INF = 1ll << 60; [[maybe_unused]] const int inf = 0x3fffffff;
template<typename A, typename B> istream &operator>>(istream &in, pair<A, B> &a) { return in >> a.first >> a.second; }
template<typename T> istream &operator>>(istream &in, vector<T> &a) { for (T &x : a) in >> x; return in; }
template<typename T> ostream &operator<<(ostream &out, const vector<T> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? " " : "") << a[i]; return out; }
template<typename T> ostream &operator<<(ostream &out, const vector<vector<T>> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? "\n" : "") << a[i]; return out; }
template<typename T> void Sort(vector<T> &a) { sort(a.begin(), a.end()); }
template<typename T, typename C> void Sort(vector<T> &a, C cmp) { sort(a.begin(), a.end(), cmp); }
template<typename T> void Unique(vector<T> &a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}


pst operator+(const pst &x, const pst &y) {
    return {x.first + y.first, x.second + y.second};
}

auto Main(int = 0) {
    szt n, m, es, D;
    cin >> n >> m >> es >> D;
    vector<vector<pst>> e(m), dis(m, vector<pst>(m, {INF, INF}));
    vst at(n), cap(n);
    vector<set<szt>> has(m);
    for (szt i = 0; i < n; i++) {
        cin >> at[i] >> cap[i];
        if (i) has[at[i]].insert(i);
    }
    for (szt i = 0; i < m; i++) dis[i][i] = {0, 0};
    while (es--) {
        szt u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
        dis[u][v] = dis[v][u] = min(dis[u][v], {w, 1});
    }
    for (szt k = 0; k < m; k++) {
        for (szt u = 0; u < m; u++) {
            for (szt v = 0; v < m; v++) {
                Min(dis[u][v], dis[u][k] + dis[k][v]);
            }
        }
    }

    szt time = 0;
    while (true) {
        szt pos = at[0], nxt = 0, rem = 0;
        for (szt i = 1; i < n; i++) {
            rem += !!cap[i];
            if (cap[i] && cap[i] <= cap[0]) {
                if (!nxt) nxt = i;
                else if (cap[i] > cap[nxt]) nxt = i;
                else if (cap[i] == cap[nxt]) {
                    if (dis[pos][at[i]] < dis[pos][at[nxt]]) nxt = i;
                    else if (dis[pos][at[i]] == dis[pos][at[nxt]] && at[i] < at[nxt]) nxt = i;
                }
            }
        }
        if (!rem) {
            cout << "WIN on day " << time << " with " << cap[0] << "!\n";
            break;
        }
        if (!nxt) {
            cout << "Lose on day " << min(D, time + 1) << " with " << cap[0] << ".\n";
            break;
        } 
        time += dis[pos][at[nxt]].first + 1;
        if (time > D) {
            cout << "Game over with " << cap[0] << ".\n";
            break;
        }

        if (at[nxt] != pos) cout << "Move from " << pos << " to " << at[nxt] << ".\n";
        cout << "Get " << cap[nxt] << " at " << at[nxt] << " on day " << time << ".\n";
        pos = at[0] = at[nxt];
        cap[0] += cap[nxt];
        cap[nxt] = 0;
        has[pos].erase(nxt);
        vst lst;
        for (auto &i : has[pos]) {
            if (cap[i] <= cap[0]) lst.push_back(i);
        }
        if (lst.size() > 1) {
            for (szt i = 1; i < lst.size(); i++) {
                cap[lst[0]] += cap[lst[i]];
                cap[lst[i]] = 0;
                has[pos].erase(lst[i]);
            }
        }
        if (has[pos].size() == 1 && cap[*has[pos].begin()] <= cap[0]) {
            time++;
            szt p = *has[pos].begin();
            cout << "Get " << cap[p] << " at " << at[0] << " on day " << time << ".\n";
            cap[0] += cap[p];
            cap[p] = 0;
            has[pos].clear();
        }
    }

    return 0;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        // cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
