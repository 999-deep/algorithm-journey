// ============================================================
// 第 042 集【必备】对数器打表找规律的技巧  ·  Code01_AppleMinBags1
// 题目：买苹果使用最少袋子（暴力递归 + 打表找规律）
//   只有装 8 个、装 6 个两种袋子，每个袋子必须装满；
//   给定 n 个苹果，返回最少袋子数，凑不出返回 -1。
// 题目链接：本题无独立链接，在线测试见 Code01_AppleMinBags2
//           https://www.nowcoder.com/practice/73e0552b78474a9086781e47f4e01d73
// 原文件  ：src/class042/Code01_AppleMinBags1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_AppleMinBags1.cpp -o Code01
// ============================================================
// 买苹果使用最少袋子
// 本题已经找到了在线测试，就是本节课Code01_AppleMinBags2文件
// 有装下8个苹果的袋子、装下6个苹果的袋子，一定要保证买苹果时所有使用的袋子都装满
// 对于无法装满所有袋子的方案不予考虑，给定n个苹果，返回至少要多少个袋子
// 如果不存在每个袋子都装满的方案返回-1
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_AppleMinBags1 {

    static int bags1(int apple) {
        int ans = f(apple);
        return ans == INT_MAX ? -1 : ans;
    }

    // 当前还有rest个苹果，使用的每个袋子必须装满，返回至少几个袋子
    static int f(int rest) {
        if (rest < 0) {
            return INT_MAX;
        }
        if (rest == 0) {
            return 0;
        }
        // 使用8规格的袋子，剩余的苹果还需要几个袋子，有可能返回无效解
        int p1 = f(rest - 8);
        // 使用6规格的袋子，剩余的苹果还需要几个袋子，有可能返回无效解
        int p2 = f(rest - 6);
        p1 += p1 != INT_MAX ? 1 : 0;
        p2 += p2 != INT_MAX ? 1 : 0;
        return min(p1, p2);
    }

    // 打表看出来的规律版：奇数直接 -1；18 以下逐个枚举；
    // 18 及以上每多 8 个苹果就多 1 个袋子
    static int bags2(int apple) {
        if ((apple & 1) != 0) {
            return -1;
        }
        if (apple < 18) {
            if (apple == 0) {
                return 0;
            }
            if (apple == 6 || apple == 8) {
                return 1;
            }
            if (apple == 12 || apple == 14 || apple == 16) {
                return 2;
            }
            return -1;
        }
        return (apple - 18) / 8 + 3;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java main：把 0..99 的表打出来，用肉眼（或对数器）找规律
    for (int apple = 0; apple < 100; apple++) {
        cout << apple << " : " << Code01_AppleMinBags1::bags1(apple) << '\n';
    }
    return 0;
}
#endif