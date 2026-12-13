// ============================================================
// 第 084 集【必备】数位 dp - 上  ·  Code02_NumbersAtMostGivenDigitSet
// 题目：最大为 N 的数字组合（LeetCode 902）
//   给定一个按非递减顺序排列的数字字符串数组 digits，一定不含 '0'，无重复字符；
//   可以用任意次数 digits[i] 来写数字，返回可以生成的小于或等于 n 的正整数个数。
// 题目链接：https://leetcode.cn/problems/numbers-at-most-n-given-digit-set/
// 原文件  ：src/class084/Code02_NumbersAtMostGivenDigitSet.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NumbersAtMostGivenDigitSet.cpp -o Code02
// 提交 LeetCode 时把结构体名 Code02_NumbersAtMostGivenDigitSet 改成 Solution。
// 两个版本：atMostNGivenDigitSet1 是「fix + free」两维状态的原始数位 dp，
//          atMostNGivenDigitSet2 是把它拆成「先算位数不足的，再算等长的」的优化版，
//          两者答案相同，保留是为了对照状态设计的差异。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_NumbersAtMostGivenDigitSet {

    static int atMostNGivenDigitSet1(vector<string>& strs, int num) {
        int tmp = num / 10;
        int len = 1;
        int offset = 1;
        while (tmp > 0) {
            tmp /= 10;
            len++;
            offset *= 10;
        }
        int m = (int)strs.size();
        vector<int> digits(m);
        for (int i = 0; i < m; i++) {
            digits[i] = stoi(strs[i]);
        }
        return f1(digits, num, offset, len, 0, 0);
    }

    // offset是辅助变量，完全由len决定，只是为了方便提取num中某一位数字，不是关键变量
    // 还剩下len位没有决定
    // 如果之前的位已经确定比num小，那么free == 1，表示接下的数字可以自由选择
    // 如果之前的位和num一样，那么free == 0，表示接下的数字不能大于num当前位的数字
    // 如果之前的位没有使用过数字，fix == 0
    // 如果之前的位已经使用过数字，fix == 1
    // 返回最终<=num的可能性有多少种
    static int f1(vector<int>& digits, int num, int offset, int len, int free, int fix) {
        if (len == 0) {
            return fix == 1 ? 1 : 0;
        }
        int ans = 0;
        // num在当前位的数字
        int cur = (num / offset) % 10;
        if (fix == 0) {
            // 之前从来没有选择过数字
            // 当前依然可以不要任何数字，累加后续的可能性
            ans += f1(digits, num, offset / 10, len - 1, 1, 0);
        }
        if (free == 0) {
            // 不能自由选择的情况
            for (int i : digits) {
                if (i < cur) {
                    ans += f1(digits, num, offset / 10, len - 1, 1, 1);
                } else if (i == cur) {
                    ans += f1(digits, num, offset / 10, len - 1, 0, 1);
                } else {
                    // i > cur
                    break;
                }
            }
        } else {
            // 可以自由选择的情况
            ans += (int)digits.size() * f1(digits, num, offset / 10, len - 1, 1, 1);
        }
        return ans;
    }

    static int atMostNGivenDigitSet2(vector<string>& strs, int num) {
        int m = (int)strs.size();
        vector<int> digits(m);
        for (int i = 0; i < m; i++) {
            digits[i] = stoi(strs[i]);
        }
        int len = 1;
        int offset = 1;
        int tmp = num / 10;
        while (tmp > 0) {
            tmp /= 10;
            len++;
            offset *= 10;
        }
        // cnt[i] : 已知前缀比num小，剩下i位没有确定，请问前缀确定的情况下，一共有多少种数字排列
        // cnt[0] = 1，表示后续已经没有了，前缀的状况都已确定，那么就是1种
        // cnt[1] = m
        // cnt[2] = m * m
        // cnt[3] = m * m * m
        // ...
        vector<int> cnt(len);
        cnt[0] = 1;
        int ans = 0;
        for (int i = m, k = 1; k < len; k++, i *= m) {
            cnt[k] = i;
            ans += i;
        }
        return ans + f2(digits, cnt, num, offset, len);
    }

    // offset是辅助变量，由len确定，方便提取num中某一位数字
    // 还剩下len位没有决定，之前的位和num一样
    // 返回最终<=num的可能性有多少种
    static int f2(vector<int>& digits, vector<int>& cnt, int num, int offset, int len) {
        if (len == 0) {
            // num自己
            return 1;
        }
        // cur是num当前位的数字
        int cur = (num / offset) % 10;
        int ans = 0;
        for (int i : digits) {
            if (i < cur) {
                ans += cnt[len - 1];
            } else if (i == cur) {
                ans += f2(digits, cnt, num, offset / 10, len - 1);
            } else {
                break;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    int m, num;
    while (cin >> m) {
        vector<string> strs(m);
        for (int i = 0; i < m; i++) {
            cin >> strs[i];
        }
        cin >> num;
        cout << Code02_NumbersAtMostGivenDigitSet::atMostNGivenDigitSet2(strs, num) << "\n";
    }
    return 0;
}
#endif