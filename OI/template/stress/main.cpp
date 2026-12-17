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
#define XSTR(x) #x
#define luogu(x) XSTR(D:/code/OI/luogu/problems/x.cpp)
#define CF(x) XSTR(D:/code/OI/codeforces/x.cpp)
#define CFContest(x, y) XSTR(D:/code/OI/contests/CF/x/x##y.cpp)
// #include "test.cpp"
// #include luogu(P2292)
#include CFContest(2297, D1)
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

int main() {
    szt T = 1;
    szt seed = time(0);
    for (szt i = 0; i < T; i++) {
        szt cur = i + seed;
        if (!solve(cur)) {
            cerr << "Wrong Answer Occured! see the log file for more informations(" << LOG_OUT << ").\n";
            freopen(LOG_OUT.c_str(), "a", stderr);
            cerr << "Wrong Answer in test " << i + 1 << " with seed of " << cur << "\n";
            return 1;
        }
    }
    cerr << "All tests Passed!\n";
    return 0;
}
