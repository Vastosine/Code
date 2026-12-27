#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
using namespace std;

szt gen() {
    cout << rnd(1, 100) << "\n";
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
    // cout << vll{0, 0, 0};
    open();
    return 0;
}