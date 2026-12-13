// ============================================================
// 079【必备】树型dp-下  ·  Code05_CourseSelection1
// 题目：选课（树上 01 背包，普通解法）
//   N 门课，每门有 1 个直接先修课（或没有），选 M 门，学分最大
// 题目链接：https://www.luogu.com.cn/problem/P2014
// 原文件  ：src/class079/Code05_CourseSelection1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_CourseSelection1.cpp -o Code05_1
// 提交时请把类名改成 "Main"，可以直接通过（洛谷 P2014，ACM 模式）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 普通解法，邻接表建图 + 相对好懂的动态规划
// 几乎所有题解都是普通解法的思路，只不过优化了常数时间、做了空间压缩
// 但时间复杂度依然是O(n * 每个节点的孩子平均数量 * m的平方)
struct Code05_CourseSelection1 {

    static const int MAXN = 301;

    inline static int nums[MAXN];

    inline static vector<vector<int>> graph;

    inline static vector<vector<vector<int>>> dp;

    inline static int n, m;

    static void build(int n) {
        // Java 的 static 代码块在这里等价成「第一次用到时按 MAXN 开好」
        if ((int)graph.size() < MAXN) {
            graph.assign(MAXN, vector<int>());
        }
        for (int i = 0; i <= n; i++) {
            graph[i].clear();
        }
    }

    static int compute() {
        // 对应 Java 的 dp[i] = new int[graph.get(i).size() + 1][m + 1]
        dp.assign(n + 1, vector<vector<int>>());
        for (int i = 0; i <= n; i++) {
            dp[i].assign(graph[i].size() + 1, vector<int>(m + 1, -1));
        }
        return f(0, (int)graph[0].size(), m);
    }

    // 当前来到i号节点为头的子树
    // 只在i号节点、及其i号节点下方的前j棵子树上挑选节点
    // 一共挑选k个节点，并且保证挑选的节点连成一片
    // 返回最大的累加和
    static int f(int i, int j, int k) {
        if (k == 0) {
            return 0;
        }
        if (j == 0 || k == 1) {
            return nums[i];
        }
        if (dp[i][j][k] != -1) {
            return dp[i][j][k];
        }
        int ans = f(i, j - 1, k);
        // 第j棵子树头节点v
        int v = graph[i][j - 1];
        for (int s = 1; s < k; s++) {
            ans = max(ans, f(i, j - 1, k - s) + f(v, (int)graph[v].size(), s));
        }
        dp[i][j][k] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int a, b;
    while (scanf("%d %d", &a, &b) == 2) {
        // 节点编号从0~n
        Code05_CourseSelection1::n = a;
        Code05_CourseSelection1::m = b + 1;
        Code05_CourseSelection1::build(a);
        for (int i = 1, pre; i <= a; i++) {
            scanf("%d", &pre);
            Code05_CourseSelection1::graph[pre].push_back(i);
            scanf("%d", &Code05_CourseSelection1::nums[i]);
        }
        printf("%d\n", Code05_CourseSelection1::compute());
    }
    return 0;
}
#endif