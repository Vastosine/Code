#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
using namespace std;

szt gen() {
    ll n = rnd(1, 10), m = rnd(1, 10), q = rnd(1, n * m);
    cout << n << " " << m << " " << q << "\n";
    while (q--) {
        cout << rndArray(2, 1ll, n * m) << "\n";
    }
    return 0;
}

int main() {
    open(IN_IN, 1);
    szt T = 1;
    // cout << T << "\n";
    while (T--) {
        szt c = gen();
        while (c--) cout << "\n";
    }
    open();
    return 0;
}