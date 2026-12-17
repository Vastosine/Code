#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
using namespace std;

szt gen() {
    szt n = rnd(2, 5), m = rnd(2, 5);
    cout << n << " " << m << "\n" << rndArray(n, 0, m - 1) << "\n";
    return 0;
}

int main() {
    open(IN_IN, 1);
    szt T = 1000;
    cout << T << "\n";
    while (T--) {
        szt c = gen();
        while (c--) cout << "\n";
    }
    open();
    return 0;
}