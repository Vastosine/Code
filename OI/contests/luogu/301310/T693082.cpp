// Problem : T693082 「ICerOI Round 2」？！题题！？ https://www.luogu.com.cn/problem/T693082?contestId=301310
// Time    : 2026-12-12 14:00:10
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std; typedef long long ll; typedef vector<bool> vb; typedef vector<int> vi; typedef vector<ll> vll; typedef pair<int, int> pii; typedef pair<ll, ll> pll;
typedef unsigned long long szt; typedef vector<szt> vst; typedef pair<szt, szt> pst;
[[maybe_unused]] const ll INF = 1ll << 60; [[maybe_unused]] const int inf = 0x3fffffff;
template<typename A, typename B> istream &operator>>(istream &in, pair<A, B> &a) { return in >> a.first >> a.second; }
template<typename T> istream &operator>>(istream &in, vector<T> &a) { for (T &x : a) in >> x; return in; }
template<typename T> ostream &operator<<(ostream &out, const vector<T> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? " " : "") << a[i]; return out; }
template<typename T> ostream &operator<<(ostream &out, const vector<vector<T>> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? "\n" : "") << a[i]; return out; }
template<typename T> void Sort(vector<T> &a) { sort(a.begin(), a.end()); }
template<typename T, typename C> void Sort(vector<T> &a, C cmp) { sort(a.begin(), a.end(), cmp); }
template<typename T> void Unique(vector<T> &a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }
void init() {}

auto Main(int = 0) {
    szt n;
    string s;
    cin >> n >> s;
    szt len = s.length();
    if (n & 1) {
        for (szt l = 0; l < len; l++) {
            if (s[l] > 'a') {
                szt r = l;
                while (r < len && s[r] == s[l]) r++;
                for (szt i = l; i < r; i++) s[i] = 'a';
                break;
            }
        }
    } else {
        if (s[0] == 'z') return s;
        // szt pos = s.find_first_not_of('z');
        // if (!~pos) return s;
        // string t = s.substr(0, pos);
        // s = s.substr(pos);
        if (s[0] == 'a') {
            if (s[1] == 'a') {
                s[0] = 'z';
                return s;
            }
            // if (s[2] == 'a') s[1000000000] = 0;
            szt l = s[1] == 'b' ? s.find_first_not_of('a', 2) : 1, r = l;
            if (!~l) l = s.length();
            char c = l == 1 ? 'b' : 'a';
            while (r < len && s[r] == s[l]) r++;
            for (szt i = l; i < r; i++) s[i] = c;
        } else {
            szt l = s.find_first_not_of('a', 1), r = l;
            if (!~l) {
                s[0] = 'z';
                return s;
            }
            while (r < len && s[r] == s[l]) r++;
            for (szt i = l; i < r; i++) s[i] = 'a';
        }
        s[0] = 'z';
    }
    return s;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    for (int c = 0; c < C; c++) {
        [[maybe_unused]] auto ans = Main(c);
        cout << ans << "\n";
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
