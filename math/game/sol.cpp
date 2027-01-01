// Codebreaker for the "guess the permutation, only exact-position count"
// game in main.cpp.
//
// Default mode is an interactive solver:
//   input:  n
//   output: a permutation guess (n space-separated integers)
//   input:  c = number of correct positions
//   ...
// It stops after printing the correct guess.
//
// For n <= 5 it uses an exact minimax strategy. The optimal worst-case
// numbers of guesses (including the final correct guess) are:
//   n = 1: 1, n = 2: 2, n = 3: 4, n = 4: 5, n = 5: 6.
//
// For 6 <= n <= 9 it falls back to candidate elimination (finite guarantee,
// not optimal).
//
// Extra local modes:
//   sol --verify N     exhaustively verify all N! secrets for N <= 5
//   sol --demo N s1..sN  print a playthrough for a given secret
//   sol --demo         read n and the secret permutation from stdin

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <vector>

using namespace std;

struct Mask {
    uint64_t lo = 0;
    uint64_t hi = 0;

    bool empty() const { return (lo | hi) == 0; }
    int count() const {
        return __builtin_popcountll(lo) + __builtin_popcountll(hi);
    }
};

static Mask operator&(Mask a, Mask b) {
    return {a.lo & b.lo, a.hi & b.hi};
}

static bool operator==(Mask a, Mask b) {
    return a.lo == b.lo && a.hi == b.hi;
}

struct MaskHash {
    size_t operator()(Mask m) const {
        uint64_t x = m.lo + 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        x ^= x >> 31;
        uint64_t y = m.hi + 0x517cc1b727220a95ULL;
        y = (y ^ (y >> 30)) * 0xbf58476d1ce4e5b9ULL;
        y = (y ^ (y >> 27)) * 0x94d049bb133111ebULL;
        y ^= y >> 31;
        return (size_t)(x ^ (y + 0x9e3779b97f4a7c15ULL + (x << 6) + (x >> 2)));
    }
};

static vector<vector<int>> allPermutations(int n) {
    vector<vector<int>> res;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    do {
        res.push_back(p);
    } while (next_permutation(p.begin(), p.end()));
    return res;
}

static int matches(const vector<int>& a, const vector<int>& b) {
    int c = 0;
    for (size_t i = 0; i < a.size(); ++i) c += (a[i] == b[i]);
    return c;
}

static void printGuess(const vector<int>& p) {
    for (size_t i = 0; i < p.size(); ++i) {
        if (i) cout << ' ';
        cout << p[i];
    }
    cout << '\n' << flush;
}

// Exact optimal solver for n <= 5.
class OptimalSolver {
public:
    explicit OptimalSolver(int n) : n(n), perm(allPermutations(n)) {
        int P = (int)perm.size();
        groups.assign(P, {});
        for (int g = 0; g < P; ++g) {
            for (int s = 0; s < P; ++s) {
                int c = matches(perm[g], perm[s]);
                setBit(groups[g][c], s);
            }
        }
    }

    const vector<int>& permutation(int id) const { return perm[id]; }
    int size() const { return (int)perm.size(); }

    Mask allCandidates() const {
        Mask m;
        for (int s = 0; s < size(); ++s) setBit(m, s);
        return m;
    }

    Mask filter(Mask candidates, int guessId, int feedback) const {
        return candidates & groups[guessId][feedback];
    }

    int score(int guessId, int secretId) const {
        return matches(perm[guessId], perm[secretId]);
    }

    int chooseGuess(Mask candidates) {
        if (candidates.count() == 1) return firstBit(candidates);

        int P = size();
        int bestWorst = 1000;
        int bestGuess = -1;

        for (int g = 0; g < P; ++g) {
            int worst = 0;
            bool useful = true;

            for (int r = 0; r <= n - 2; ++r) {
                Mask sub = candidates & groups[g][r];
                if (sub.empty()) continue;
                if (sub == candidates) {
                    useful = false;
                    break;
                }
                worst = max(worst, solve(sub));
                if (worst + 1 >= bestWorst) {
                    useful = false;
                    break;
                }
            }

            if (useful && worst + 1 < bestWorst) {
                bestWorst = worst + 1;
                bestGuess = g;
            }
        }

        return bestGuess;
    }

private:
    int n;
    vector<vector<int>> perm;
    vector<array<Mask, 6>> groups;
    unordered_map<Mask, uint8_t, MaskHash> memo;

    static void setBit(Mask& m, int i) {
        if (i < 64) m.lo |= 1ULL << i;
        else m.hi |= 1ULL << (i - 64);
    }

    static int firstBit(Mask m) {
        if (m.lo) return __builtin_ctzll(m.lo);
        return 64 + __builtin_ctzll(m.hi);
    }

    int solve(Mask candidates) {
        if (candidates.count() <= 1) return 1;

        auto it = memo.find(candidates);
        if (it != memo.end()) return it->second;

        int best = 1000;
        int P = size();

        for (int g = 0; g < P; ++g) {
            int worst = 0;
            bool useful = true;

            for (int r = 0; r <= n - 2; ++r) {
                Mask sub = candidates & groups[g][r];
                if (sub.empty()) continue;
                if (sub == candidates) {
                    useful = false;
                    break;
                }
                worst = max(worst, solve(sub));
                if (worst + 1 >= best) {
                    useful = false;
                    break;
                }
            }

            if (useful) best = min(best, worst + 1);
        }

        memo.emplace(candidates, (uint8_t)best);
        return best;
    }
};

// Finite guaranteed fallback for 6 <= n <= 9.
class EliminationSolver {
public:
    explicit EliminationSolver(int n) : n(n), perm(allPermutations(n)) {
        cand.resize(perm.size());
        iota(cand.begin(), cand.end(), 0);
    }

    const vector<int>& permutation(int id) const { return perm[id]; }

    int firstGuess() const { return 0; }

    int nextGuess() const { return cand.front(); }

    void filter(int guessId, int feedback) {
        vector<int> next;
        next.reserve(cand.size());
        for (int s : cand) {
            if (matches(perm[guessId], perm[s]) == feedback) next.push_back(s);
        }
        cand.swap(next);
    }

    int candidateCount() const { return (int)cand.size(); }

private:
    int n;
    vector<vector<int>> perm;
    vector<int> cand;
};

static void verify(int n) {
    if (n < 1 || n > 5) {
        cerr << "--verify only supports 1 <= n <= 5\n";
        return;
    }

    OptimalSolver solver(n);
    Mask all = solver.allCandidates();
    int worstSteps = 0;
    int worstSecret = -1;

    for (int s = 0; s < solver.size(); ++s) {
        Mask candidates = all;
        int guess = 0;
        int steps = 1;

        while (true) {
            int feedback = solver.score(guess, s);
            if (feedback == n) break;
            candidates = solver.filter(candidates, guess, feedback);
            guess = solver.chooseGuess(candidates);
            ++steps;
        }

        if (steps > worstSteps) {
            worstSteps = steps;
            worstSecret = s;
        }
    }

    cout << "verified n=" << n << " secrets=" << solver.size()
         << " worst_guesses=" << worstSteps << "\n";
    if (worstSecret >= 0) {
        cout << "worst secret: ";
        printGuess(solver.permutation(worstSecret));
    }
}

static void playthrough(int n, const vector<int>& secret) {
    if (n < 1 || n > 9) {
        cerr << "supported range: 1 <= n <= 9\n";
        return;
    }

    if (n <= 5) {
        OptimalSolver solver(n);
        Mask candidates = solver.allCandidates();
        int guess = 0;
        int steps = 1;

        while (true) {
            cout << "guess " << steps << ": ";
            printGuess(solver.permutation(guess));
            int feedback = 0;
            for (int i = 0; i < n; ++i)
                feedback += (solver.permutation(guess)[i] == secret[i]);
            cout << "feedback: " << feedback << '\n';
            if (feedback == n) break;
            candidates = solver.filter(candidates, guess, feedback);
            guess = solver.chooseGuess(candidates);
            ++steps;
        }
        cout << "solved in " << steps << " guesses\n";
    } else {
        EliminationSolver solver(n);
        int guess = solver.firstGuess();
        int steps = 1;

        while (true) {
            cout << "guess " << steps << ": ";
            printGuess(solver.permutation(guess));
            int feedback = 0;
            for (int i = 0; i < n; ++i)
                feedback += (solver.permutation(guess)[i] == secret[i]);
            cout << "feedback: " << feedback << '\n';
            if (feedback == n) break;
            solver.filter(guess, feedback);
            guess = solver.nextGuess();
            ++steps;
        }
        cout << "solved in " << steps << " guesses\n";
    }
}

static void demo() {
    int n;
    if (!(cin >> n)) {
        cerr << "failed to read n from stdin; try --demo N s1 s2 ... sN\n";
        return;
    }
    if (n < 1 || n > 9) {
        cerr << "supported range: 1 <= n <= 9\n";
        return;
    }

    vector<int> secret(n);
    for (int& x : secret) {
        if (!(cin >> x)) {
            cerr << "failed to read secret permutation from stdin\n";
            return;
        }
    }

    playthrough(n, secret);
}

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc >= 2 && string(argv[1]) == "--verify") {
        int n = (argc >= 3 ? stoi(argv[2]) : 5);
        verify(n);
        return 0;
    }
    if (argc >= 2 && string(argv[1]) == "--demo") {
        if (argc >= 3) {
            int n = stoi(argv[2]);
            if (n < 1 || n > 9) {
                cerr << "supported range: 1 <= n <= 9\n";
                return 1;
            }
            if (argc < 3 + n) {
                cerr << "not enough secret values on the command line\n";
                return 1;
            }
            vector<int> secret(n);
            for (int i = 0; i < n; ++i) secret[i] = stoi(argv[3 + i]);
            playthrough(n, secret);
        } else {
            demo();
        }
        return 0;
    }

    int n;
    if (!(cin >> n)) {
        cerr << "failed to read n from stdin\n";
        return 1;
    }
    if (n < 1 || n > 9) {
        cerr << "supported range: 1 <= n <= 9\n";
        return 1;
    }

    if (n <= 5) {
        OptimalSolver solver(n);
        Mask candidates = solver.allCandidates();
        int guess = 0;

        while (true) {
            printGuess(solver.permutation(guess));

            int feedback;
            if (!(cin >> feedback)) return 0;

            if (feedback == n) break;
            candidates = solver.filter(candidates, guess, feedback);
            guess = solver.chooseGuess(candidates);
        }
    } else {
        EliminationSolver solver(n);
        int guess = solver.firstGuess();

        while (true) {
            printGuess(solver.permutation(guess));

            int feedback;
            if (!(cin >> feedback)) return 0;

            if (feedback == n) break;
            solver.filter(guess, feedback);
            guess = solver.nextGuess();
        }
    }

    return 0;
}
