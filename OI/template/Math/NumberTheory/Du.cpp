#include "sieve.cpp"

ll eFunction(ll x) { return x == 1; }
ll cFunction(ll) { return 1; }
ll idFunction(ll x) { return x; }

template<typename F, typename FM, typename G, typename H>
ll Du(szt n, const vector<F> &sf, FM &&fm, G &&sg, H &&sh) {
    if (n < sf.size()) return sf[n];
    if (auto it = fm.find(n); it != fm.end()) return it->second;
    ll res = sh(n);
    for (szt l = 1, r = 1; l < n; l = r) {
        szt x = n / (l + 1);
        r = n / x;
        res -= (ll) (sg(r) - sg(l)) * Du(x, sf, fm, sg, sh);
    }
    fm[n] = res;
    return res;
}

int main() {
    szt n;
    cin >> n;
    sieve(2e6);
    auto Mu = mu;
    vll Phi(phi.size());
    for (szt i = 1; i < Mu.size(); i++) Mu[i] += Mu[i - 1];
    for (szt i = 1; i < Phi.size(); i++) Phi[i] = phi[i] + Phi[i - 1];
    unordered_map<ll, ll> MMap, PMap;
    while (n--) {
        szt x;
        cin >> x;
        cout << Du(x, Phi, PMap, idFunction, [] (ll x) { return x * (x + 1) / 2; }) << " ";
        cout << Du(x, Mu, MMap, idFunction, cFunction) << "\n";
    }
}
