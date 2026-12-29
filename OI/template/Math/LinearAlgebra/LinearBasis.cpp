#include "../../init.cpp"

vst getBasis(const vst &a, bool reduce = 0, szt width = 64) {
    vst p(width);
    for (szt x : a) {
        for (szt i = width - 1; ~i; i--) {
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
