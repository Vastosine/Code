
#include <cstdlib>
#include <iostream>
#include <string>
using namespace std;

int system(const string &s) {
    return system(s.c_str());
}

int main(int argc, char **args) {
    if (argc < 2) cerr << "Args Not found!";
    string dir = string(args[1]) + "\\";
    string tem = "template.cpp";
    system("mkdir " + dir);
    int n = 15;
    if (argc > 2) sscanf(args[2], "%d", &n);
    for (int i = 1; i <= n; i++) {
        system("copy " + tem + " " + dir + to_string(i) + ".cpp");
    }
    system("code " + dir);
}