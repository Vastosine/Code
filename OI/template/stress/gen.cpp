#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
using namespace std;

szt gen() {
    szt n = rnd(3, 6);
    cout << n << "\n";
    for (auto &i : rndStrings(n, {3, 5}, 1, '0', '1')) cout << i << '\n';
    // GenTree(n, 0, rnd(1, 0x7fffffff)).print(1);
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