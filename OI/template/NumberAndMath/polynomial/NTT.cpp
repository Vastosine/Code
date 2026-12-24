#include "../../init.cpp"

const int M = 998244353, G = 3;

class NTT {
  public:
    static szt qpow(szt x, szt n) {
        x = (x % M + M) % M;
        szt res = 1;
        while (n) {
            if (n & 1) (res *= x) %= M;
            x = x * x % M;
            n >>= 1;
        }
        return res % M;
    }

    static void getBitReverse(vst &rev, szt k) {
        szt n = 1ull << k;
        rev.assign(n, 0);
        for (szt i = 1; i < n; i++) {
            rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
        }
    }

    static void DFT(vst &a, const vst &rev, szt k, int mode = 1) {
        szt n = 1ull << k;
        for (szt i = 0; i < n; i++) if (i < rev[i]) swap(a[i], a[rev[i]]);
        for (szt d = 1; d <= k; d++) {
            szt len = 1ull << (d - 1);
            szt w = qpow(G, (M - 1) / (len << 1));
            if (mode == -1) w = qpow(w, M - 2);
            for (szt i = 0; i < n; i += len << 1) {
                szt cur = 1;
                for (szt j = 0; j < len; j++, (cur *= w) %= M) {
                    szt u = a[i + j], v = a[i + j + len] * cur % M;
                    a[i + j] = (u + v) % M;
                    a[i + j + len] = (u + M - v) % M;
                }
            }
        }
        if (mode == -1) {
            szt inv = qpow(n, M - 2);
            for (auto &i : a) (i *= inv) %= M;
        }
    }

    template<typename T>
    NTT(const vector<T> &A, const vector<T> &B) : n(A.size()), m(B.size()), s((A.empty() || B.empty()) ? 0 : n + m - 1) {
        if (!s) return ;
        k = 0, N = 1;
        while (N < s) k++, N <<= 1;
        assert((M - 1) % N == 0);
        assign(N, a, b);
        for (szt i = 0; i < n; i++) a[i] = (A[i] % M + M) % M;
        for (szt i = 0; i < m; i++) b[i] = (B[i] % M + M) % M;
        getBitReverse(rev, k);
        DFT(a, rev, k);
        DFT(b, rev, k);
        c.assign(N, 0);
        for (szt i = 0; i < N; i++) {
            c[i] = (a[i] * b[i]) % M;
        }
        DFT(c, rev, k, -1);
        c.resize(s);
    }

    operator vst() { return c; }
  private:
    szt n, m, s, N, k;
    vst a, b, c;
    vst rev;
};

int main() {
    szt n, m;
    cin >> n >> m;
    vll a(n + 1), b(m + 1);
    cin >> a >> b;
    cout << (vst) NTT(a, b) << "\n";
}