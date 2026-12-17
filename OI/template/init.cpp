#ifndef __INIT__
#define __INIT__

#include <algorithm>
#include <iostream>
#include <vector>
#include <cstring>

using namespace std; typedef long long ll; typedef vector<bool> vb; typedef vector<int> vi; typedef vector<ll> vll; typedef pair<int, int> pii; typedef pair<ll, ll> pll;
typedef unsigned long long szt; typedef vector<szt> vst; typedef pair<szt, szt> pst;
[[maybe_unused]] const ll INF = 1ll << 60; [[maybe_unused]] const int inf = 0x3fffffff;
template<typename A, typename B> istream &operator>>(istream &in, pair<A, B> &a) { return in >> a.first >> a.second; }
template<typename T> istream &operator>>(istream &in, vector<T> &a) { for (T &x : a) in >> x; return in; }
template<typename T> ostream &operator<<(ostream &out, const vector<T> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? " " : "") << a[i]; return out; }
template<typename T> ostream &operator<<(ostream &out, const vector<vector<T>> &a) { for (szt i = 0; i < a.size(); i++) out << (i ? "\n" : "") << a[i]; return out; }
template<typename T> void Sort(vector<T> &a) { sort(a.begin(), a.end()); }
template<typename T, typename C> void Sort(vector<T> &a, C cmp) { sort(a.begin(), a.end(), cmp); }
template<typename... Args> void assign(szt n, vector<Args> &...args) { (..., args.assign(n, {})); }
template<typename T> T Max(T &x, const T &y) { return x = max(x, y); } template<typename T> T Min(T &x, const T &y) { return x = min(x, y); }
template<typename T> void Unique(vector<T> &a) { sort(a.begin(), a.end()), a.erase(unique(a.begin(), a.end()), a.end()); }
int popcnt(szt x) { return __builtin_popcountll(x); }

const string IO_FOLDER = "D:/code/IO/";
const string IN_IN = IO_FOLDER + "in.in";
const string OUT_OUT = IO_FOLDER + "out.out";
const string ANS_OUT = IO_FOLDER + "ans.out";
const string CON = "con";

bool open(const string &file, bool write) {
    if (!freopen(file.c_str(), write ? "w" : "r", stdout)) {
        cerr << "freopen failed: " << strerror(errno) << "\n";
        return false;
    }
    return true;
}

// mode = 0 : read
// mode = 1 : write
// mode = 2 : read & write
bool open(const string &file = "con", int mode = 2) {
    bool ret = true;
    if (!(mode & 1)) ret &= open(file, false);
    if (mode) ret &= open(file, true);
    return ret;
}


#endif