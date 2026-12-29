#include "../init.cpp"
#include "../Utilty/random.cpp"
#include "../Utilty/file.cpp"
#include "../Utilty/log.cpp"

namespace Brute {
// #include "D:\code\OI\template\Math\NumberTheory\sqrtDecomposition.cpp"
#include "brute.cpp"
}

namespace Gen {
#include "gen.cpp"
}

namespace Test {
#define XSTR(x) #x
#define luogu(x) XSTR(D:/code/OI/problems/x.cpp)
#define CF(x) XSTR(D:/code/OI/problems/x.cpp)
#define CFContest(x, y) XSTR(D:/code/OI/contests/CF/x/x##y.cpp)
// #include "D:\code\OI\template\Math\NumberTheory\sqrtDecomposition.cpp"
// #include luogu(P1272)
#include CFContest(2301, E)
#undef XSTR
#undef luogu
#undef CF
#undef CFContest
}

template<typename F>
void test(F &&f, const string &in = IN_IN, const string &out = OUT_OUT) {
    open(in, 0);
    open(out, 1);
    f();
    open();
}

const string compare = "FC " + OUT_OUT + " " + ANS_OUT + " > NUL";

bool solve(szt seed) {
    rng.seed(seed);
    Gen::main();
    test(Test::main);
    test(Brute::main, IN_IN, ANS_OUT);
    int result = system(compare.c_str());
    return !result;
}

const szt M = 1e9 + 7;

int main() {
    szt T = 5000;
    szt seed = time(0);
    for (szt i = 0; i < T; i++) {
        szt cur = i * M + seed;
        if (!solve(cur)) {
            LOG("Wrong Answer in test ", i + 1, " with seed of ", cur);
            // freopen(LOG_OUT.c_str(), "a", stderr);
            // cerr << "Wrong Answer in test " << i + 1 << " with seed of " << cur << "\n";
            return 1;
        }
    }
    LOG("All tests Passed!");
    return 0;
}
