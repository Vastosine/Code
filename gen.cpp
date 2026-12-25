#include <cstdlib>
#include <cstring>
#include <random>
#include "OI/template/init.cpp"
using namespace std;

mt19937_64 rng;
ll rnd(ll l, ll r) { return rng() % (r - l + 1) + l; }

int gen() {
    szt n = rnd(2, 5), m = rnd(2, 5);
    cout << n << " " << m << "\n";
    for (szt i = 0; i < n; i++) cout << rnd(0, m - 1) << " ";
    return 0;
}

int main() {
    if (!freopen("D:/code/IO/in.in", "w", stdout)) {
        fprintf(stderr, "freopen failed: %s\n", strerror(errno));
        return 1;
    }
    szt T = 1000;
    cout << T << "\n";
    while (T--) {
        gen();
        cout << "\n";
    }
    freopen("con", "w", stdout);
}

// int system(const string &s) { return system(s.c_str()); }

// int main() {
//     szt T = 100;
//     string workspace = "D:/code/";
//     string brute = workspace + "..cpp";
//     string test = workspace + "OI/problems/old/2026/12/03/P4072_3.cpp";
//     string bruteOut = workspace + "tmp/brute.exe";
//     string testOut = workspace + "tmp/test.exe";
//     string input = workspace + "IO/in.in";
//     string output = workspace + "IO/out.out";
//     string ans = workspace + "IO/ans.out";
//     system("g++ " + brute + " -o " + bruteOut);
//     system("g++ " + test + " -o " + testOut);
//     while (T--) {
//         if (gen()) return 1;
//         system(bruteOut + "<" + input + ">" + ans);
//         system(testOut + "<" + input + ">" + output);
//         system("fc " + ans + " " + output);
//     }
// }