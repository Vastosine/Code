#include "../../init.cpp"
#include <cmath>
#include <iomanip>
#include <vector>

using Comp = complex<double>;
using vc = vector<Comp>;

const double PI = acos(-1);

szt get2k(szt n) { return n--, n |= n >> 1, n |= n >> 2, n |= n >> 4, n |= n >> 8, n |= n >> 16, n |= n >> 32, ++n; }

vc FFT(const vc &a, szt n, int rev = 1) {
    if (n <= 1) return a;
    vector<vc> b(2, vc(n >> 1));
    for (szt i = 0; i < a.size(); i++) {
        b[i & 1][i >> 1] = a[i];
    }
    b[0] = FFT(b[0], n >> 1, rev);
    b[1] = FFT(b[1], n >> 1, rev);
    Comp cur = 1, step = exp(Comp(0, 2 * PI * rev / n));
    vc res(n);
    for (szt i = 0; i < n >> 1; i++) {
        res[i] = b[0][i] + cur * b[1][i];
        res[i + (n >> 1)] = b[0][i] - cur * b[1][i];
        cur *= step;
    }
    return res;
}

vc mul(const vc &a, const vc &b) {
    vc ans(a.size());
    for (szt i = 0; i < a.size(); i++) {
        ans[i] = a[i] * b[i];
    }
    return ans;
}

int main() {
    szt n, m;
    cin >> n >> m;
    n++;
    m++;
    vc a(n), b(m);
    cin >> a >> b;
    szt p = get2k(n + m + 1);
    
    auto ans = FFT(mul(FFT(a, p), FFT(b, p)), p, -1);
    vector<double> res;
    for (auto i : ans) res.push_back(i.real() / p);
    while (res.size() > 1 && !res.back()) res.pop_back();
    for (auto i : res) cout << fixed << setprecision(0) << i << " ";
}