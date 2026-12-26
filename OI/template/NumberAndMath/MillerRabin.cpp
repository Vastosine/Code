#include "../init.cpp"

const int MRP[] = {2,325,9375,28178,450775,9780504,1795265022};

template<typename T = ll>
T qpow(T x, T n, T m) {
    x = (x % m + m) % m;
    T res = 1;
    while (n) {
        if (n & 1) (res *= x) %= m;
        x = x * x % m;
        n >>= 1;
    }
    return res % m;
}

bool MillerRabin(szt n) {
    if (n < 3 || !(n & 1)) return n == 2;
    szt u = n - 1, t = 0;
    while (!(u & 1)) t++, u /= 2;
    auto test = [&] (szt a) {
        auto x = qpow<__uint128_t>(a, u, n);
        if (!x || x == 1 || x == n - 1) return true;
        for (szt i = 0; i < t; i++, x = x * x % n) {
            if (x == n - 1) return true;
            if (x != 1 && x != n - 1 && x * x % n == 1) return false;
        }
        return false;
    };
    for (szt a : MRP) {
        a %= n;
        if (!test(a)) return false;
    }
    return true;
}

int main() {
    szt n;
    cin >> n;
    while (n--) {
        szt x;
        cin >> x;
        cout << MillerRabin(x) << "\n";
    }
}