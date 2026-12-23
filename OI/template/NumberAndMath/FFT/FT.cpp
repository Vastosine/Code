#include "tools.cpp"

auto FT(auto &&f, double T = 2 * PI, double eps = 1e-4) {
    ll n = 10;
    map<ll, Comp> a;
    for (ll w = -n; w <= n; w++) {
        a[w] = getComplexIntegral(
            [&] (double t) {
                return f(t) * exp(-w * t * I); 
            },
            -T / 2, T / 2, eps
        ) / (T);
        if (abs(a[w]) > precision) cout << setprecision(4) << w << "\t: " << a[w] << "\n";
    }
    return a;
}

Comp W(double x) {
    return exp(x * I);
}

Comp f(double t) {
    return W(t) + 2.0 * W(3.0 * t);
}

int main() {
    FT(f);
    cout << "\n";
    FT([] (double t) { return f(t) * f(t); });
}