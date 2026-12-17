#ifndef VAS_FILE
#define VAS_FILE

#include "../init.cpp"

const string IO_FOLDER = "D:\\code\\IO\\";
const string IN_IN = IO_FOLDER + "in.in";
const string OUT_OUT = IO_FOLDER + "out.out";
const string ANS_OUT = IO_FOLDER + "ans.out";
const string CON = "con";

bool _open(const string &file, bool write) {
    if (!freopen(file.c_str(), write ? "w" : "r", write ? stdout : stdin)) {
        cerr << "freopen failed: " << strerror(errno) << "\n";
        return false;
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