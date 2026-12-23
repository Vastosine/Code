#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
using namespace std;

szt gen() {
    ll n = rnd(3, 5);
    ll m = rnd(3, 5);
    cout << vll{n, m} << "\n";
    cout << rndArray(n + 1, -10, 10) << "\n";
    cout << rndArray(m + 1, -10, 10) << "\n";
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