#include <random>
#include "OI/template/init.cpp"
using namespace std;

mt19937_64 rng;
ll rnd(ll l, ll r) { return rng() % (r - l + 1) + l; }

int main() {
    // freopen("D:\\code\\IO\\in.in", "w", stdout);
    szt n = 10, s = rnd(1, 100);
    cout << n << " " << s << "\n";
    while (n--) cout << rnd(-10, 10) << " " << rnd(1, 10) << "\n";
}