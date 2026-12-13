// ============================================================
// 第 101 集【扩展】KMP算法相关题目  ·  Code01_RepeatMinimumLength
// 题目：最短循环节的长度（洛谷 P4391 [BOI2009] Radio Transmission 无线传输）
//   给你一个字符串s，它一定是由某个循环节不断自我连接形成的
//   题目保证至少重复2次，但是最后一个循环节不一定完整
//   现在想知道s的最短循环节是多长
// 题目链接：https://www.luogu.com.cn/problem/P4391
// 原文件  ：src/class101/Code01_RepeatMinimumLength.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_RepeatMinimumLength.cpp -o Code01
// 提交时把 struct 名改成 Main（原 Java 注释要求）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_RepeatMinimumLength {

    static const int MAXN = 1000001;

    inline static int next[MAXN];   // KMP 的 next 数组（C++17 类内 inline static）

    inline static int n;

    inline static string s;

    static void mainIO() {
        cin >> n;
        cin >> s;
    }

    // 最短循环节 = n - next[n]
    static int compute() {
        nextArray();
        return n - next[n];
    }

    static void nextArray() {
        next[0] = -1;
        next[1] = 0;
        int i = 2, cn = 0;
        while (i <= n) {
            if (s[i - 1] == s[cn]) {
                next[i++] = ++cn;
            } else if (cn > 0) {
                cn = next[cn];
            } else {
                next[i++] = 0;
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code01_RepeatMinimumLength::mainIO();
    cout << Code01_RepeatMinimumLength::compute() << "\n";
    return 0;
}
#endif