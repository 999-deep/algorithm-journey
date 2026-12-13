// ============================================================
// 第 050 集【必备】双指针技巧与相关题目  ·  Code05_ContainerWithMostWater
// 题目：盛最多水的容器（Container With Most Water）
//   第 i 条线是 (i,0)-(i,height[i])，找两条线与 x 轴围成容器
//   求容器能装的最大水量（不能倾斜）
// 题目链接：https://leetcode.cn/problems/container-with-most-water/
// 原文件  ：src/class050/Code05_ContainerWithMostWater.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_ContainerWithMostWater.cpp -o Code05
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_ContainerWithMostWater {

    // 时间复杂度O(n)，额外空间复杂度O(1)
    // 关键：宽度由 r-l 决定，能变宽只能靠移动较矮的那根线；
    //       移动较矮的一侧，宽度变小、高度可能变大，才可能得到更优解；
    //       移动较高的一侧，宽度变小而高度受制于矮的那根，一定不会更好，可以直接淘汰。
    static int maxArea(vector<int>& height) {
        int ans = 0;
        for (int l = 0, r = (int)height.size() - 1; l < r;) {
            ans = max(ans, min(height[l], height[r]) * (r - l));
            if (height[l] <= height[r]) {
                l++;
            } else {
                r--;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> height(n);
    for (int i = 0; i < n; i++) cin >> height[i];
    cout << Code05_ContainerWithMostWater::maxArea(height) << '\n';
    return 0;
}
#endif