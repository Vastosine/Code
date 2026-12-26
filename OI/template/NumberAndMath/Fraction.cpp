#include "../init.cpp"

const ll M = 998244353;

class Fraction {
  public:
    ll num, den;

    Fraction(ll num = 0, ll den = 1) : num(fix(num)), den(fix(den)) {}

    Fraction operator+(const Fraction &f) const {
        return {(num * f.den + den * f.num) % M, (den * f.den) % M};
    }
    Fraction operator-() const { return {fix(-num), den}; }
    Fraction operator-(const Fraction &f) const { return *this + -f; }
    Fraction operator*(const Fraction &f) const { return {num * f.num % M, den * f.den % M}; }
    Fraction operator/(const Fraction &f) const { return {num * f.den % M, den * f.num % M}; }

    Fraction operator+(ll x) const {
        return {fix(num + den * x), den};
    }
    Fraction operator-(ll x) const { return *this + -x; }
    Fraction operator*(ll x) const { return {fix(x % M * num), den}; }
    Fraction operator/(ll x) const { return {num , fix(x % M * den)}; }
    Fraction inv() const { return {den, num}; }

  private:
    static ll gcd(ll x, ll y) { return fix(::__gcd(x, y)); }

    static ll fix(ll x) { return (x % M + M) % M; }
};
