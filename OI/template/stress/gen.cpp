#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
using namespace std;

szt gen() {
    szt n = rnd(1, 1e3), m = rnd(2, 5);
    cout << n << "\n" << m << "\n";
    cout << rndStrings(m, {1, 3}, 1, '0', '2') << "\n";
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