// ============================================================
// 第 147 集【卡特兰数】  ·  Code04_UniqueTrees
// 题目：不同结构的二叉树数量（LeetCode 96. Unique Binary Search Trees）
//   一共有 n 个节点，认为节点之间无差别，
//   返回能形成多少种不同结构的二叉树。
// 题目链接：https://leetcode.cn/problems/unique-binary-search-trees/
// 原文件  ：src/class147/Code04_UniqueTrees.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_UniqueTrees.cpp -o Code04
// 提交 LeetCode 时把类名改成 Solution（只保留 numTrees 方法）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_UniqueTrees {

    // 数据量小用哪个公式都可以
    // 不用考虑溢出、取模等问题
    // 同时注意到n的范围并不大，直接使用公式4
    static int numTrees(int n) {
        vector<int> f(n + 1);
        f[0] = f[1] = 1;
        for (int i = 2; i <= n; i++) {
            for (int l = 0, r = i - 1; l < i; l++, r--) {
                f[i] += f[l] * f[r];
            }
        }
        return f[n];
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    printf("%d\n", Code04_UniqueTrees::numTrees(n));
    return 0;
}
#endif