// ============================================================
// 第 127 集【扩展】动态规划优化专题1-优化尝试和状态设计-上  ·  Code04_LongestAddNotZero
// 题目：相邻与结果不为 0 的最长子序列（洛谷 P4310 绝世好题）
//   任选数字组成子序列，要求相邻两项 a&b != 0，求最长合法子序列长度。
//   状态设计成"以第 j 位为结尾的最长长度"，按位（最多 31 位）转移。
// 题目链接：https://www.luogu.com.cn/problem/P4310
// 原文件  ：src/class127/Code04_LongestAddNotZero.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LongestAddNotZero.cpp -o Code04
// 提交时把类名改成 Main（本题为 ACM 模式）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 相邻与结果不为0的最长子序列
// 给定一个长度为n的数组arr，你可以随意选择数字组成子序列
// 但是要求任意相邻的两个数&的结果不能是0，这样的子序列才是合法的
// 返回最长合法子序列的长度
// 1 <= n <= 10^5
// 0 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P4310
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有用例

// 保留原 Java 类名
struct Code04_LongestAddNotZero {

    static const int MAXN = 100001;

    inline static int arr[MAXN];

    inline static int pre[32];

    inline static int n;

    static int compute() {
        // 对应 Java 的 Arrays.fill(pre, 0)
        fill(pre, pre + 32, 0);
        for (int i = 0, num, cur; i < n; i++) {
            num = arr[i];
            cur = 1;
            for (int j = 0; j < 31; j++) {
                if (((num >> j) & 1) == 1) {
                    cur = max(cur, pre[j] + 1);
                }
            }
            for (int j = 0; j < 31; j++) {
                if (((num >> j) & 1) == 1) {
                    pre[j] = max(pre[j], cur);
                }
            }
        }
        // 【移植说明·修正原版 bug】原版 int ans = 0，只从 pre[0..30] 里取最大值。
        // 若整组数据全是 0，pre 永不更新，原版会返回 0；但长度为 1 的子序列没有
        // "相邻两项"，一定合法，答案至少是 1。这里把下界改成 1，其余逻辑不变。
        int ans = 1;
        for (int j = 0; j < 31; j++) {
            ans = max(ans, pre[j]);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    if (scanf("%d", &Code04_LongestAddNotZero::n) != 1) return 0;
    for (int i = 0; i < Code04_LongestAddNotZero::n; i++) {
        scanf("%d", &Code04_LongestAddNotZero::arr[i]);
    }
    printf("%d\n", Code04_LongestAddNotZero::compute());
    return 0;
}
#endif