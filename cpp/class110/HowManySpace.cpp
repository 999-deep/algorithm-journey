// ============================================================
// 第 110 集【扩展】线段树专题1-线段树原理和代码详解  ·  HowManySpace
// 题目：线段树范围为 1 ~ n 时，需要几倍空间才够用？
//   按「左孩子 i*2、右孩子 i*2+1、根是 1」的经典设定，
//   枚举 n = 1..10000，算出递归展开过程中出现过的最大下标，
//   也就是信息数组至少要开多大，并统计最大倍数。
// 题目链接：无（课件配套的验证程序）
// 原文件  ：src/class110/HowManySpace.java
// 编译    ：g++ -std=c++17 -O2 -Wall HowManySpace.cpp -o HowManySpace
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct HowManySpace {

    // 范围l~r，信息存在独立数组的i位置
    // 返回递归展开的过程中出现的最大编号
    static int maxi(int l, int r, int i) {
        if (l == r) {
            return i;
        } else {
            int mid = (l + r) >> 1;
            return std::max(maxi(l, mid, i << 1), maxi(mid + 1, r, i << 1 | 1));
        }
    }
};

#ifndef NO_MAIN
int main() {
    int n = 10000;
    int a = 0;
    int b = 0;
    double t = 0;
    for (int i = 1; i <= n; i++) {
        int space = HowManySpace::maxi(1, i, 1);
        double times = (double)space / (double)i;
        // 原 java 是字符串拼接 "范围[1~" + i + "]，需要空间" + space + "，倍数=" + times
        // Java 的 double 会打印成 3.0 这种形式，C++ 默认只打印 3，不影响数值结论
        cout << "范围[1~" << i << "]，" << "需要空间" << space << "，倍数=" << times << "\n";
        if (times > t) {
            a = i;
            b = space;
            t = times;
        }
    }
    cout << "其中的最大倍数，范围[1~" << a << "]，" << "需要空间" << b << "，倍数=" << t << "\n";
    return 0;
}
#endif