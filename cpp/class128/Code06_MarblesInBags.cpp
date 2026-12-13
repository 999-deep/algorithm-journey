// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  Code06_MarblesInBags
// 题目：将珠子放进背包中（Put Marbles in Bags）
//   n 个珠子（weights[i]），放进 k 个背包：背包不能为空；同一背包里的珠子
//   必须是原数组上一段连续区间；区间 [i,j] 的价格是 weights[i]+weights[j]。
//   返回所有分配方案中「最大分数 - 最小分数」。
// 题目链接：https://leetcode.cn/problems/put-marbles-in-bags/
// 原文件  ：src/class128/Code06_MarblesInBags.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MarblesInBags.cpp -o Code06_MarblesInBags
// 说明    ：LeetCode 模式，原 java 没有 main。
//           提交 LeetCode 时把类名 Code06_MarblesInBags 改成 Solution。
//           这里的 main 只是编译/自测用的示例，被 #ifndef NO_MAIN 包住。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_MarblesInBags {

    // 把一条分界线放在 i 和 i+1 之间，贡献就是 weights[i]+weights[i+1]
    // 一共要放 k-1 条分界线，所以最大分 = 取最大的 k-1 个相邻和，
    // 最小分 = 取最小的 k-1 个相邻和，两者相减即可。
    static long long putMarbles(vector<int>& weights, int k) {
        int n = (int)weights.size();
        vector<long long> split(max(n - 1, 0), 0);
        for (int i = 1; i < n; i++) {
            split[i - 1] = (long long)weights[i - 1] + weights[i];
        }
        std::sort(split.begin(), split.end());
        long long small = 0;
        long long big = 0;
        for (int i = 0, j = n - 2, p = 1; p < k; i++, j--, p++) {
            small += split[i];
            big += split[j];
        }
        return big - small;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) {
        return 0;
    }
    vector<int> weights(n);
    for (int i = 0; i < n; i++) {
        cin >> weights[i];
    }
    cout << Code06_MarblesInBags::putMarbles(weights, k) << '\n';
    return 0;
}
#endif