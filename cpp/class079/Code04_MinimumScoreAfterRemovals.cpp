// ============================================================
// 079【必备】树型dp-下  ·  Code04_MinimumScoreAfterRemovals
// 题目：从树中删除边的最小分数
//   树 n 个点带权 nums，删两条不同的边分成三个连通块，
//   分数 = 三块异或值的 max - min，求最小分数
// 题目链接：https://leetcode.cn/problems/minimum-score-after-removals-on-a-tree/
// 原文件  ：src/class079/Code04_MinimumScoreAfterRemovals.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MinimumScoreAfterRemovals.cpp -o Code04
// 提交 LeetCode 时把类名 Code04_MinimumScoreAfterRemovals 改成 Solution
// 说明    ：原 Java 数组名叫 xor，xor 是 C++ 的运算符别名（等价 ^），
//           不能作标识符，这里统一改名为 xr，语义与下标完全不变
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_MinimumScoreAfterRemovals {

    static const int MAXN = 1001;

    // 下标为原始节点编号
    inline static int dfn[MAXN];

    // 下标为dfn序号（原变量名 xor，C++ 里 xor 是关键字，改名 xr）
    inline static int xr[MAXN];

    // 下标为dfn序号
    inline static int size[MAXN];

    inline static int dfnCnt;

    static int minimumScore(vector<int>& nums, vector<vector<int>>& edges) {
        int n = (int)nums.size();
        vector<vector<int>> graph(n);
        for (vector<int>& edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        for (int i = 0; i < n; i++) {
            dfn[i] = 0;
        }
        dfnCnt = 0;
        f(nums, graph, 0);
        int m = (int)edges.size();
        int ans = INT_MAX;
        for (int i = 0, a, b, pre, pos, sum1, sum2, sum3; i < m; i++) {
            a = max(dfn[edges[i][0]], dfn[edges[i][1]]);
            for (int j = i + 1; j < m; j++) {
                b = max(dfn[edges[j][0]], dfn[edges[j][1]]);
                if (a < b) {
                    pre = a;
                    pos = b;
                } else {
                    pre = b;
                    pos = a;
                }
                sum1 = xr[pos];
                // xr[1] : 整棵树的异或和
                // 因为头节点是0，一定拥有最小的dfn序号1
                // f函数调用的时候，也是从0节点开始的
                if (pos < pre + size[pre]) {
                    sum2 = xr[pre] ^ xr[pos];
                    sum3 = xr[1] ^ xr[pre];
                } else {
                    sum2 = xr[pre];
                    sum3 = xr[1] ^ sum1 ^ sum2;
                }
                ans = min(ans, max(max(sum1, sum2), sum3) - min(min(sum1, sum2), sum3));
            }
        }
        return ans;
    }

    // 当前来到原始编号u，遍历u的整棵树
    static void f(const vector<int>& nums, const vector<vector<int>>& graph, int u) {
        int i = ++dfnCnt;
        dfn[u] = i;
        xr[i] = nums[u];
        size[i] = 1;
        for (int v : graph[u]) {
            if (dfn[v] == 0) {
                f(nums, graph, v);
                xr[i] ^= xr[dfn[v]];
                size[i] += size[dfn[v]];
            }
        }
    }
};

#ifndef NO_MAIN
// 输入：n，nums[0..n-1]，随后 n-1 行边
int main() {
    int n;
    while (scanf("%d", &n) == 1) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &nums[i]);
        }
        vector<vector<int>> edges(n - 1, vector<int>(2));
        for (int i = 0; i < n - 1; i++) {
            scanf("%d %d", &edges[i][0], &edges[i][1]);
        }
        printf("%d\n", Code04_MinimumScoreAfterRemovals::minimumScore(nums, edges));
    }
    return 0;
}
#endif