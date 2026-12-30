#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
using namespace std;

szt gen() {
    szt n = rnd(3, 15), m = n - 1;
    cout << vst{n, m} << "\n" << rndArray(n, 1, 10) << "\n";
    GenTree(n).print();
    // set<pst> e;
    // while (e.size() < m) {
    //     szt u = rnd(1, n), v = rnd(1, n);
    //     if (u == v) continue;
    //     if (u > v) swap(u, v);
    //     e.insert({u, v});
    // }
    // for (auto &[u, v] : e) cout << u << " " << v << "\n";
    return 1;
}

int main() {
    open(IN_IN, 1);
    szt T = 100;
    cout << T << "\n";
    while (T--) {
        szt c = gen();
        while (c--) cout << "\n";
    }
    // cout << vll{0, 0, 0};
    open();
    return 0;
}