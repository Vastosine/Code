#include <algorithm>
#include <iostream>
#include <random>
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
template<typename T> void Unique(T &&a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
template<typename T> void Reverse(T &&a) { reverse(a.begin(), a.end()); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
int popcnt(szt x) { return __builtin_popcountll(x); }

mt19937_64 rng;
ll rnd(ll l, ll r) { return rng() % (r - l + 1) + l; }
void init() { rng.seed(time(0)); }
vst randPermutation(szt n) {
	vector<pll> a(n);
	for (szt i = 0; i < n; i++) {
		a[i] = {rng(), i + 1};
	}
    Sort(a);
	vst res;
	for (auto &[u, v] : a) res.push_back(v);
	return res;
}

auto Main(int = 0) {
	cout << "(type -1 to exit the program) n = ";
	ll n;
	cin >> n;
    if (n < 0) return -1;
	vst ans = randPermutation(n);
    vll res(n);
    szt tries = 0;
    while (true) {
        cout << "Please input you guess (a permutation 1 to " << n << ") (type -1 to exit this game):\n";
        bool exit = 0;
        for (auto &x : res) {
            cin >> x;
            if (x < 0) {
                exit = 1;
                break;
            }
        }
        if (exit) break;
        auto check = [&] () {
            int cnt = 0;
            auto tmp = res;
            Unique(tmp);
            if (tmp.size() != n || tmp[0] < 1 || tmp.back() > n) return -1;
            for (szt i = 0; i < n; i++) {
                cnt += res[i] == ans[i];
                if (res[i] < 0) return -2;
            }
            return cnt;
        };
        auto cnt = check();
        if (cnt == -2) break;
        if (cnt == -1) {
            cout << "Your guess is invaild! (not a permutation or out of value range)\n";
            continue;
        }
        tries++;
        if (cnt == ans.size()) {
            cout << "Congratulation! You get the true answer after " << tries << "tries!\n";
            break;
        }
        cout << "There are " << cnt << " position(s) being true\n";
    }
    cout << "The answer is: " << ans << "\n";
    system("pause");
    return 0;
}

int main() {
    // ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    const string OUT[2] = {"NO", "YES"}; init(); int C = 1;
    // cin >> C;
    while (true) {
        [[maybe_unused]] auto ans = Main();
        if (ans == -1) break;
        // cout << OUT[ans] << "\n";
        // ans.empty() ? cout << OUT[0] << "\n" : cout << OUT[1] << "\n" << ans << "\n";
    }
    return 0;
}
