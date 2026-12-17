#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"

namespace Brute {
#include "brute.cpp"
}

namespace Gen {
#include "gen.cpp"
}

namespace Test {
#include "test.cpp"
}

template<typename F>
void test(F &&f, const string &in = IN_IN, const string &out = OUT_OUT) {
    open(in, 0);
    open(out, 1);
    f();
    open();
}

const string compare = "FC " + OUT_OUT + " " + ANS_OUT;

bool solve() {
    ll seed = time(0);
    rng.seed(seed);
    Gen::main();
    test(Test::main);
    test(Brute::main, IN_IN, ANS_OUT);
    cerr << compare << "\n";
    int result = system("cmd /c FC.exe D:\\code\\IO\\out.out D:\\code\\IO\\ans.out");
    cerr << result;
    return true;
}

int main() {
    szt T = 1;
    while (T--) {
        if (!solve()) {
            cerr << "ERROR";
            return 1;
        }
    }
    return 0;
}
