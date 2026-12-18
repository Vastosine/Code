#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
using namespace std;

szt gen() {
    szt n = rnd(3, 7);
    cout << GenTree(n, 0, 0x7fffffff).edges();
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