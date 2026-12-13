// ============================================================
// 第 074 集【必备】背包dp-分组背包、完全背包  ·  Code01_PartitionedKnapsack
// 题目：分组背包(模版)
//   背包容量 m，n 个货物，每个货物有体积、价值、组号，
//   同组只能挑 1 件，求容量内最大价值。
// 题目链接：https://www.luogu.com.cn/problem/P1757
// 原文件  ：src/class074/Code01_PartitionedKnapsack.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PartitionedKnapsack.cpp -o Code01
// 提交洛谷时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_PartitionedKnapsack {

    static const int MAXN = 1001;
    static const int MAXM = 1001;

    // arr[i][0] i号物品的体积
    // arr[i][1] i号物品的价值
    // arr[i][2] i号物品的组号
    inline static int arr[MAXN][3];

    inline static int dp[MAXM];

    inline static int m, n;

    // 严格位置依赖的动态规划
    static int compute1() {
        int teams = 1;
        for (int i = 2; i <= n; i++) {
            if (arr[i - 1][2] != arr[i][2]) {
                teams++;
            }
        }
        // 组的编号1~teams
        // dp[i][j] : 1~i是组的范围，每个组的物品挑一件，容量不超过j的情况下，最大收益
        // 原 java 局部变量也叫 dp，和静态数组 dp 同名遮蔽，这里改名 table
        vector<vector<int>> table(teams + 1, vector<int>(m + 1, 0));
        // table[0][....] = 0
        for (int start = 1, end = 2, i = 1; start <= n; i++) {
            while (end <= n && arr[end][2] == arr[start][2]) {
                end++;
            }
            // start ... end-1 -> i组
            for (int j = 0; j <= m; j++) {
                // arr[start...end-1]是当前组，组号一样
                // 其中的每一件商品枚举一遍
                table[i][j] = table[i - 1][j];
                for (int k = start; k < end; k++) {
                    // k是组内的一个商品编号
                    if (j - arr[k][0] >= 0) {
                        table[i][j] = max(table[i][j], table[i - 1][j - arr[k][0]] + arr[k][1]);
                    }
                }
            }
            // start去往下一组的第一个物品
            // 继续处理剩下的组
            start = end++;
        }
        return table[teams][m];
    }

    // 空间压缩
    static int compute2() {
        // dp[0][...] = 0
        fill(dp, dp + m + 1, 0);
        for (int start = 1, end = 2; start <= n;) {
            while (end <= n && arr[end][2] == arr[start][2]) {
                end++;
            }
            // start....end-1
            for (int j = m; j >= 0; j--) {
                for (int k = start; k < end; k++) {
                    if (j - arr[k][0] >= 0) {
                        dp[j] = max(dp[j], arr[k][1] + dp[j - arr[k][0]]);
                    }
                }
            }
            start = end++;
        }
        return dp[m];
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 StreamTokenizer 一直读到 EOF，这里用 cin 同样循环读
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code01_PartitionedKnapsack::m >> Code01_PartitionedKnapsack::n) {
        int n = Code01_PartitionedKnapsack::n;
        for (int i = 1; i <= n; i++) {
            cin >> Code01_PartitionedKnapsack::arr[i][0]
                >> Code01_PartitionedKnapsack::arr[i][1]
                >> Code01_PartitionedKnapsack::arr[i][2];
        }
        // 原 java: Arrays.sort(arr, 1, n + 1, (a, b) -> a[2] - b[2]);
        // Java 对象数组排序是稳定的（TimSort），这里同样对 1..n 按组号做稳定排序。
        // 注意：C++ 不能直接对 int[3] 数组元素做 sort（数组不可拷贝），先排下标再落回 arr
        vector<int> order(n);
        iota(order.begin(), order.end(), 1);
        stable_sort(order.begin(), order.end(), [](int a, int b) {
            return Code01_PartitionedKnapsack::arr[a][2] < Code01_PartitionedKnapsack::arr[b][2];
        });
        static int tmp[Code01_PartitionedKnapsack::MAXN][3];
        for (int i = 1; i <= n; i++) {
            for (int d = 0; d < 3; d++) {
                tmp[i][d] = Code01_PartitionedKnapsack::arr[order[i - 1]][d];
            }
        }
        for (int i = 1; i <= n; i++) {
            for (int d = 0; d < 3; d++) {
                Code01_PartitionedKnapsack::arr[i][d] = tmp[i][d];
            }
        }
        cout << Code01_PartitionedKnapsack::compute1() << '\n';
    }
    return 0;
}
#endif