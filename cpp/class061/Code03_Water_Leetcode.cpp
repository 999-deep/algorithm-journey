// ============================================================
// 第 061 集【必备】最小生成树  ·  Code03_Water_Leetcode
// 题目：水资源分配优化（LeetCode 1168，会员题）
//   n 栋房子，i 号房打井花费 wells[i-1]，管道 pipes[j]={u,v,cost}；
//   求让所有房子都有水的最小总花费
// 题目链接：https://leetcode.cn/problems/optimize-water-distribution-in-a-village/
// 原文件  ：src/class061/Code03_Water_Leetcode.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Water_Leetcode.cpp -o Code03_Water_Leetcode
// 提交 LeetCode 时把结构体名 Code03_Water_Leetcode 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 特别说明
// 本题目前变成了 Leetcode 会员题，如果不想充值会员，可以去洛谷提交
// 洛谷 P1550 是同样的题，本节课代码 Code03_Water_Luogu 就是实现
//
// 水资源分配优化
// 村里面一共有 n 栋房子。我们希望通过建造水井和铺设管道来为所有房子供水。
// 对于每个房子 i，我们有两种可选的供水方案：一种是直接在房子内建造水井
// 成本为 wells[i - 1] （注意 -1 ，因为 索引从0开始 ）
// 另一种是从另一口井铺设管道引水，数组 pipes 给出了在房子间铺设管道的成本，
// 其中每个 pipes[j] = [house1j, house2j, costj]
// 代表用管道将 house1j 和 house2j连接在一起的成本。连接是双向的。
// 请返回 为所有房子都供水的最低总成本
// 测试链接 : https://leetcode.cn/problems/optimize-water-distribution-in-a-village/
struct Code03_Water_Leetcode {

    static const int MAXN = 10010;

    inline static array<int, 3> edges[MAXN << 1];

    inline static int cnt;

    inline static int father[MAXN];

    static void build(int n) {
        cnt = 0;
        for (int i = 0; i <= n; i++) {
            father[i] = i;
        }
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    // 如果x和y，原本是一个集合，返回false
    // 如果x和y，不是一个集合，合并之后后返回true
    // 注：原方法名 union 是 C++ 关键字，改名 merge
    static bool merge(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            return true;
        } else {
            return false;
        }
    }

    static bool cmp(const array<int, 3>& a, const array<int, 3>& b) {
        return a[2] < b[2];
    }

    static int minCostToSupplyWater(int n, const vector<int>& wells, const vector<vector<int>>& pipes) {
        build(n);
        for (int i = 0; i < n; i++, cnt++) {
            // wells : 100   30
            //         0(1)  1(2)
            edges[cnt][0] = 0;
            edges[cnt][1] = i + 1;
            edges[cnt][2] = wells[i];
        }
        for (size_t i = 0; i < pipes.size(); i++, cnt++) {
            edges[cnt][0] = pipes[i][0];
            edges[cnt][1] = pipes[i][1];
            edges[cnt][2] = pipes[i][2];
        }
        sort(edges, edges + cnt, cmp);
        int ans = 0;
        for (int i = 0; i < cnt; i++) {
            if (merge(edges[i][0], edges[i][1])) {
                ans += edges[i][2];
            }
        }
        return ans;
    }

};