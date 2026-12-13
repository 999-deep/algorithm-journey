// ============================================================
// 第 053 集【必备】单调栈-下  ·  Code01_MaximumWidthRamp
// 题目：最大宽度坡（Maximum Width Ramp）
//   给定数组 A，坡是 (i, j) 满足 i < j 且 A[i] <= A[j]，宽度为 j - i，
//   求最大宽度，不存在返回 0。
// 题目链接：https://leetcode.cn/problems/maximum-width-ramp/
// 原文件  ：src/class053/Code01_MaximumWidthRamp.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MaximumWidthRamp.cpp -o Code01
// 提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MaximumWidthRamp {

    static const int MAXN = 50001;
    inline static int stack[MAXN];   // 单调递减栈，存下标
    inline static int r = 0;

    static int maxWidthRamp(vector<int>& arr) {
        // 令r=1相当于0位置进栈了
        // stack[0] = 0，然后栈的大小变成1
        r = 1;
        int n = (int)arr.size();
        if (n == 0) {
            r = 0;
            return 0;
        }
        stack[0] = 0;
        for (int i = 1; i < n; i++) {
            if (arr[stack[r - 1]] > arr[i]) {
                stack[r++] = i;
            }
        }
        int ans = 0;
        for (int j = n - 1; j >= 0; j--) {
            while (r > 0 && arr[stack[r - 1]] <= arr[j]) {
                ans = max(ans, j - stack[--r]);
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 本地自测：先读 n，再读 n 个整数，输出最大宽度
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << Code01_MaximumWidthRamp::maxWidthRamp(arr) << '\n';
    return 0;
}
#endif