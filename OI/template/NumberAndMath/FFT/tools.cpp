#include "../../init.cpp"
#include <ostream>

const double PI = acos(-1);
using Comp = complex<double>;
using vc = vector<Comp>;
const Comp I(0, 1);


double precision = 1e-3;

ostream &operator<<(ostream &out, const Comp &c) {
    double e = pow(10, -precision) / 2;
    bool hasR = abs(c.real()) > e;
    bool hasI = abs(c.imag()) > e;
    if (!hasI && !hasR) return out << 0;
    if (hasR) out << c.real();
    if (hasI) {
        if (abs(c.imag() - 1) > precision) out << c.imag();
        out << "i";
    }
    return out;
}

double getIntegral(auto &&f, double l, double r, double dx = 1e-6) {
    double res = 0;
    for (double x = l; x < r; x += dx) {
        res += f(x) * dx;
    }
    return res;
}

Comp getComplexIntegral(auto &&f, double l, double r, double dx = 1e-6) {
    Comp res = 0;
    for (double x = l; x < r; x += dx) {
        res += f(x) * dx;
    }
    return res;
}

template<typename T>
vector<T> applyFunction(auto &&f, const vector<T> &a) {
    vector<T> res(a.size());
    for (szt i = 0; i < a.size(); i++) {
        res[i] = f(a[i]);
    }
    return res;
}
