#include <ctime>
#include <iostream>
#include <string>
#include "../Utilty/file.cpp"

using namespace std;

string now_str() {
    time_t t = time(nullptr);
    tm tmv{};
    localtime_s(&tmv, &t);              // 本地时间
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmv);
    return buf;
}

void log_init() {
    static bool inited = false;
    if (!inited) {
        freopen(LOG_OUT.c_str(), "a", stderr);
        inited = true;
    }
}

template<typename... Args> void LOG(Args &&...args) {
    log_init();
    cerr << "[" << now_str() << "] ";
    ((cerr << args), ...);   // 用 << 折叠；逗号折叠 (args, ...) 只会得到最后一个参数
    cerr << '\n';
}
