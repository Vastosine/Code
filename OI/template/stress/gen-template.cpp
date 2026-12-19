// 对拍生成器模板：把本文件复制/改名为 gen.cpp，与 main.cpp、brute.cpp 同目录使用。
// 用 stress.bat 自动编译时默认是 C++14，本模板不含 C++17 特性。
// 当前示例：第一行输出 T，然后每组输出 n 和 n 个整数；按题目输入格式修改生成逻辑。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

static mt19937_64 rng;

// 闭区间 [l, r] 内的随机整数
template<class T>
T rnd(T l, T r) {
    return l + (T)(rng() % (ull)(r - l + 1));
}

// 随机字符串
string rndStr(int len, char l = 'a', char r = 'z') {
    string s(len, ' ');
    for (int i = 0; i < len; ++i) s[i] = (char)rnd((int)l, (int)r);
    return s;
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // 每次运行 gen.exe 都会用时间重新播种；也可传参固定种子：gen.exe 12345 > in.in
    ull seed = argc > 1 ? strtoull(argv[1], NULL, 10)
                        : (ull)chrono::steady_clock::now().time_since_epoch().count();
    rng.seed(seed);

    int T = 1;                  // 多测改成：T = (int)rnd(1, 3);
    cout << T << '\n';          // 单测题：删除本行，并把主程序里的 cin >> T 注释掉
    while (T--) {
        int n = (int)rnd(1, 8);
        cout << n << '\n';
        for (int i = 0; i < n; ++i)
            cout << rnd(1, 10) << " \n"[i + 1 == n];
    }
    return 0;
}
