#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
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

static ofstream log_file;

void log_init() {
    static bool inited = false;
    if (!inited) {
        log_file.open(LOG_OUT.c_str(), ios::app);
        inited = true;
    }
}

template<typename... Args> void LOG(Args &&...args) {
    log_init();
    ostringstream oss;
    oss << "[" << now_str() << "] ";
    ((oss << args), ...);   // 用 << 折叠；逗号折叠 (args, ...) 只会得到最后一个参数
    string msg = oss.str();
    cerr << msg << '\n';
    log_file << msg << '\n';
    log_file.flush();
}
