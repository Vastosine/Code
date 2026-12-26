#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
#include "../NumberAndMath/linear_sieve.cpp"
using namespace std;

szt gen() {
    if (primes.empty()) sieve(1e5);
    ll m = rnd(3, 40), g = rnd(2, min(10ll, m - 1)), x = rnd(1, m - 1);
    cout << vll{g, m, x} << "\n";
    return 0;
}

int main() {
    open(IN_IN, 1);
    szt T = 100;
    // cout << T << "\n";
    while (T--) {
        szt c = gen();
        while (c--) cout << "\n";
    }
    cout << vll{0, 0, 0};
    open();
    return 0;
}