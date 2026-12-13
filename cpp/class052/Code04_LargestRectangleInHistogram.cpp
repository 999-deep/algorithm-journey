// ============================================================
// 第 052 集【必备】单调栈-上  ·  Code04_LargestRectangleInHistogram
// 题目：柱状图中最大的矩形
//   给定 n 个非负整数表示柱高（相邻、宽 1），求能勾勒出的最大矩形面积。
// 题目链接：https://leetcode.cn/problems/largest-rectangle-in-histogram
// 原文件  ：src/class052/Code04_LargestRectangleInHistogram.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LargestRectangleInHistogram.cpp -o Code04
// 提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_LargestRectangleInHistogram {

    static const int MAXN = 100001;

    inline static int stack[MAXN];
    inline static int r;

    static int largestRectangleArea(vector<int> &height) {
        int n = (int)height.size();
        r = 0;
        // 面积最大 height[cur] * n = 1e4 * 1e5 = 1e9，仍在 int 内，这里用 long long 更稳妥
        long long ans = 0;
        int cur, left;
        for (int i = 0; i < n; i++) {
            // i -> arr[i]
            while (r > 0 && height[stack[r - 1]] >= height[i]) {
                cur = stack[--r];
                left = r == 0 ? -1 : stack[r - 1];
                ans = max(ans, (long long)height[cur] * (i - left - 1));
            }
            stack[r++] = i;
        }
        while (r > 0) {
            cur = stack[--r];
            left = r == 0 ? -1 : stack[r - 1];
            ans = max(ans, (long long)height[cur] * (n - left - 1));
        }
        return (int)ans;
    }
};

#ifndef NO_MAIN
// 本地自测：n、n 个柱高 -> 最大矩形面积
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> height(n);
    for (int i = 0; i < n; i++) scanf("%d", &height[i]);
    printf("%d\n", Code04_LargestRectangleInHistogram::largestRectangleArea(height));
    return 0;
}
#endif