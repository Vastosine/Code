#include "../../init.cpp"
#include <cmath>

const double PI = acos(-1);

class FFT {
  public:
    using Comp = complex<double>;
    using vc = vector<Comp>;
    static constexpr Comp I = {0, 1};

    static szt get2k(szt n) { return n--, n |= n >> 1, n |= n >> 2, n |= n >> 4, n |= n >> 8, n |= n >> 16, n |= n >> 32, ++n; }
    
    static void getBitReverse(vst &rev, szt k) {
        szt n = 1ull << k;
        rev.assign(n, 0);
        for (szt i = 1; i < n; i++) {
            rev[i] = (rev[i >> 1] >> 1) | ((i & 1) << (k - 1));
        }
    }

    static void DFT(vc &a, const vst &rev, szt k, int mode = 1) {
        szt n = 1ull << k;
        for (szt i = 0; i < n; i++) if (i < rev[i]) swap(a[i], a[rev[i]]);
        for (szt d = 1; d <= k; d++) {
            szt len = 1ull << (d - 1);
            Comp w = exp(-mode * PI / len * I);
            for (szt i = 0; i < n; i += len << 1) {
                Comp cur = 1;
                for (szt j = 0; j < len; j++, cur *= w) {
                    Comp u = a[i + j], v = a[i + j + len] * cur;
                    a[i + j] = u + v;
                    a[i + j + len] = u - v;
                }
            }
        }
        if (mode == -1) for (auto &i : a) i /= n;
    }

    template<typename T>
    FFT(const vector<T> &A, const vector<T> &B) : n(A.size()), m(B.size()), s(n + m - 1) {
        k = 0;
        while ((1 << k) < s) k++;
        N = 1ull << k;
        assign(N, a, b);
        for (szt i = 0; i < n; i++) a[i] = A[i];
        for (szt i = 0; i < m; i++) b[i] = B[i];
        getBitReverse(rev, k);
        DFT(a, rev, k);
        DFT(b, rev, k);
        c.assign(N, 0);
        for (szt i = 0; i < N; i++) {
            c[i] = a[i] * b[i];
        }
        DFT(c, rev, k, -1);
        c.resize(s);
    }

    operator vc() { return c; }
    operator vd() {
        vd res(c.size());
        for (szt i = 0; i < s; i++) res[i] = c[i].real();
        return res;
    }
    operator vll() {
        vll res(c.size());
        for (szt i = 0; i < s; i++) res[i] = llround(c[i].real());
        return res;
    }
  private:
    szt n, m, s, N, k;
    vc a, b, c;
    vst rev;
};

int main() {
    szt n, m;
    cin >> n >> m;
    vll a(n + 1), b(m + 1);
    cin >> a >> b;
    cout << (vll) FFT(a, b) << "\n";
}