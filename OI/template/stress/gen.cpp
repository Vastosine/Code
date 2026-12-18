#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
using namespace std;

szt gen() {
    szt n = rnd(3, 7), m = rnd(3, 10);
    cout << n << "\n";
    set<string> s;
    while (s.size() < n) {
        s.insert(rndString(rnd(1, m), 'a', 'c'));
    }
    for (auto &i : s) cout << i << "\n";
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