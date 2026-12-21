#ifndef VAS_FILE
#define VAS_FILE

#include "../init.cpp"

const string IO_FOLDER = "D:\\code\\IO\\";
const string IN_IN = IO_FOLDER + "in.in";
const string OUT_OUT = IO_FOLDER + "out.out";
const string ANS_OUT = IO_FOLDER + "ans.out";
const string LOG_OUT = IO_FOLDER + "log.out";
const string CON = "con";

bool _open(const string &file, bool write) {
    // 题目里调用 ios::sync_with_stdio(false) 后，freopen 不会刷新 C++ 的 cout 缓冲；
    // 不等缓冲区自然刷出就直接 freopen(stdout)，数据会被写到之后重定向的目标（如控制台）
    if (write) cout.flush();
    string name = file;
    const char *mode = write ? "w" : "r";
    bool isCon = (file == "con" || file == "CON");
    if (isCon) {
        name = write ? "CONOUT$" : "CONIN$";
        // 控制台输出必须以读写方式打开，否则子进程（如 fc.exe）无法调用
        // GetConsoleScreenBufferInfo，会直接返回 -1
        if (write) mode = "w+";
    }
    if (!freopen(name.c_str(), mode, write ? stdout : stdin)) {
        cerr << "freopen failed: " << strerror(errno) << "\n";
        return false;
    }
    // 题目调用 ios::sync_with_stdio(false) 后，freopen 只切换了 C 的 stdin/stdout，
    // C++ 的 cin 不会清空 eofbit/failbit 和内部缓冲。不重置的话，上一轮 Test::main
    // 读到 EOF 后，下一轮 Brute::main 的 cin >> ... 会直接失败（变量未初始化）。
    if (write) {
        cout.clear();
    } else {
        cin.clear();
        if (!isCon) cin.seekg(0, ios::beg);   // 丢弃旧缓冲，从头开始读
    }
    return true;
}

// mode = 0 : read
// mode = 1 : write
// mode = 2 : read & write
bool open(const string &file = "con", szt mode = 2) {
    bool ret = true;
    if (!(mode & 1)) ret &= _open(file, false);
    if (mode) ret &= _open(file, true);
    return ret;
}

#endif