#include "../../init.cpp"

vst getBasis(vst &p, const vst &a, bool reduce = 0) {
    for (szt x : a) {
        for (szt i = p.size() - 1; ~i; i--) {
            if (!((x >> i) & 1)) continue;
            if (!p[i]) {
                p[i] = x;
                break;
            }
            else x ^= p[i];
        }
    }
    if (reduce) for (szt i = 0; i < p.size(); i++) {
        for (szt j = i + 1; j < p.size(); j++) {
            if ((p[j] >> i) & 1) p[j] ^= p[i];
        }
    }
    return p;
}

vst getBasis(const vst &a, szt width = 64, bool reduce = 0) {
    vst p(width);
    return getBasis(p, a, reduce);
}

void mergeBasis(vst &p, const vst &q) {
    getBasis(p, q);
}
