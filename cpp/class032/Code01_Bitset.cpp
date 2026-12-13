// ============================================================
// 第 032 集【必备】位图  ·  Code01_Bitset
// 题目：位图的实现（add / remove / reverse / contains）
//   用 int 数组按位记录 0~n-1 是否存在的结构，一个 int 装 32 位。
// 题目链接：无外链（原 java 只有对数器 main，与 HashSet 对拍）
// 原文件  ：src/class032/Code01_Bitset.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Bitset.cpp -o Code01
// 说明    ：ACM/对数器风格，原 java 提交时把类名改成 "Main"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_Bitset {

    // 位图的实现
    // 使用时num不要超过初始化的大小
    struct Bitset {

        // 原 java：public int[] set
        // 这里用 vector<int>，大小在构造时定死，等价于 new int[...]
        vector<int> set;

        // n个数字 : 0~n-1
        Bitset(int n) {
            // a/b如果结果想向上取整，可以写成 : (a+b-1)/b
            // 前提是a和b都是非负数
            set.assign((n + 31) / 32, 0);
        }

        static int bit(int b) {
            // 原 java 是 1 << b。b 可能等于 31，1 << 31 在 java 里正好是
            // Integer.MIN_VALUE（合法）；C++ 里对 int 左移 31 位属于未定义行为，
            // 所以这里先按无符号左移，再原样转回 int，位模式完全一致。
            return (int)(1u << b);
        }

        void add(int num) {
            set[num / 32] |= bit(num % 32);
        }

        void remove(int num) {
            set[num / 32] &= ~bit(num % 32);
        }

        void reverse(int num) {
            set[num / 32] ^= bit(num % 32);
        }

        bool contains(int num) {
            // 原 java：((set[num / 32] >> (num % 32)) & 1) == 1
            // java 的 >> 是算术右移，C++ 对负数做 >> 是实现定义行为；
            // 先转 unsigned 做逻辑右移，最高位补 0，& 1 的结果与 java 相同。
            return (((unsigned)set[num / 32] >> (num % 32)) & 1u) == 1u;
        }

    };

    // 替代 java 的 Math.random()
    inline static std::mt19937 rng{
        (unsigned)std::chrono::steady_clock::now().time_since_epoch().count()};

    static double randomDouble() {
        return std::uniform_real_distribution<double>(0.0, 1.0)(rng);
    }

    // 对数器测试
    static void test() {
        int n = 1000;
        int testTimes = 10000;
        cout << "测试开始" << '\n';
        // 实现的位图结构
        Bitset bitSet(n);
        // 直接用HashSet做对比测试
        unordered_set<int> hashSet;
        cout << "调用阶段开始" << '\n';
        for (int i = 0; i < testTimes; i++) {
            double decide = randomDouble();
            // number -> 0 ~ n-1，等概率得到
            int number = (int)(randomDouble() * n);
            if (decide < 0.333) {
                bitSet.add(number);
                hashSet.insert(number);
            } else if (decide < 0.666) {
                bitSet.remove(number);
                hashSet.erase(number);
            } else {
                bitSet.reverse(number);
                if (hashSet.count(number)) {
                    hashSet.erase(number);
                } else {
                    hashSet.insert(number);
                }
            }
        }
        cout << "调用阶段结束" << '\n';
        cout << "验证阶段开始" << '\n';
        for (int i = 0; i < n; i++) {
            if (bitSet.contains(i) != (hashSet.count(i) > 0)) {
                cout << "出错了!" << '\n';
            }
        }
        cout << "验证阶段结束" << '\n';
        cout << "测试结束" << '\n';
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java main 就是对数器，无输入输出文件格式
    ios::sync_with_stdio(false);
    Code01_Bitset::test();
    return 0;
}
#endif