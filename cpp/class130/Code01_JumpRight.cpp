// ============================================================
// 第 130 集【扩展】动态规划优化专题4-单调队列和单调栈优化 · Code01_JumpRight
// 题目：向右跳跃获得最大得分（洛谷 P1725 琪露诺）
//   给定长度为 n+1 的数组 arr，下标编号 0 ~ n，给定正数 a、b
//   一开始在 0 位置，每次可以选择 [a,b] 之间的一个整数，作为向右跳跃的距离
//   每来到一个位置 i，可以获得 arr[i] 作为得分，位置一旦大于 n 就停止
//   返回能获得的最大得分
// 题目链接：https://www.luogu.com.cn/problem/P1725
// 原文件  ：src/class130/Code01_JumpRight.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_JumpRight.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_JumpRight {

    static const int MAXN = 200001;

    // 原 Java 的 Integer.MIN_VALUE，用 INT_MIN 表示「走不到」
    static const int NA = INT_MIN;

    inline static int arr[MAXN];
    inline static int dp[MAXN];
    // 单调队列（存下标），维护 dp 值的单调递减
    inline static int queue[MAXN];
    inline static int l, r;

    inline static int n, a, b;

    // 原方法，保留方法名和变量名
    static int compute() {
        dp[0] = arr[0];
        l = r = 0;
        for (int i = 1; i <= n; i++) {
            add(i - a);
            overdue(i - b - 1);
            dp[i] = l < r ? dp[queue[l]] + arr[i] : NA;
        }
        int ans = NA;
        // 最后一跳只要能让位置超过 n 就可以停，所以终点是 [n+1-b, n]
        for (int i = n + 1 - b; i <= n; i++) {
            ans = max(ans, dp[i]);
        }
        return ans;
    }

    // 把 j 加入单调队列：队列里 dp 值从队头到队尾严格递减
    static void add(int j) {
        if (j >= 0 && dp[j] != NA) {
            while (l < r && dp[queue[r - 1]] <= dp[j]) {
                r--;
            }
            queue[r++] = j;
        }
    }

    // 过期：t 是刚刚滑出窗口的下标
    static void overdue(int t) {
        if (l < r && queue[l] == t) {
            l++;
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 静态成员都在 struct 里，main 中要用限定名访问
    using T = Code01_JumpRight;
    cin >> T::n >> T::a >> T::b;
    for (int i = 0; i <= T::n; i++) {
        cin >> T::arr[i];
    }
    cout << T::compute() << "\n";
    return 0;
}
#endif

