#ifndef VAS_RAND
#define VAS_RAND

#include "../init.cpp"
#include <random>

mt19937_64 rng;
ll rnd(ll l, ll r) { return rng() % (r - l + 1) + l; }
template<typename T, typename F>
T &&rndArray(T &&a, ll l, ll r, F &&f) {
    for (auto &&i : a) i = f(l, r);
    return a;
}
template<typename T, typename V>
T &&rndArray(T &&a, ll l, ll r) { return rndArray(a, l, r, rng); }

template<typename F>
vector<ll> rndArray(szt &n, ll l, ll r, F &&f) {
    vector<ll> a(n);
    return rndArray(a, l, r, f);
}
vector<ll> rndArray(szt &n, ll l, ll r) { return rndArray(n, l, r, rnd); }

#endif