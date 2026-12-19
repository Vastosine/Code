// 随机数代码也给你准备好了，你看多贴心
#include<iostream>
#include <random>

using namespace std;

int main() {

    random_device rd;               // 创建一个std::random_device对象

    unsigned int seed = rd();       // 生成一个随机的种子值

    mt19937 engine(seed);           // 使用随机的种子值创建一个伪随机数生成器

    // 随机一个[1, 10000]的数字
    cout << engine() % 10000 + 1 << endl;
    return 0;
}