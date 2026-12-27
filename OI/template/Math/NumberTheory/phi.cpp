#include "../../init.cpp"

vst split(szt x) {
    vst lst;
    for (szt p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            lst.push_back(p);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) lst.push_back(x);
    return lst;
}

szt phi(szt x) {
    szt res = x;
    for (szt p : split(x)) {
        res = res * (p - 1) / p;
    }
    return res;
}