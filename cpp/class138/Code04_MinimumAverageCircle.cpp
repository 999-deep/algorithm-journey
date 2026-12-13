// ============================================================
// 第 138 集【扩展】01分数规划  ·  Code04_MinimumAverageCircle
// 题目：最小圈（Minimum Average Circle / 最优比率环）
//   有向带权图，环的平均值 = 环上边权和 / 环上边数，
//   求所有环里最小的平均值，保留 8 位小数（截断）
// 题目链接：https://www.luogu.com.cn/problem/P3199
// 原文件  ：src/class138/Code04_MinimumAverageCircle.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MinimumAverageCircle.cpp -o Code04
// ============================================================
// 最小圈
// 一共有n个节点，m条有向边，每条边有权值
// 这个有向带权图中，可能有若干环，规定环的平均值为
// 环中边的权值和 / 环中边的数量
// 返回所有环的平均值中最少的平均值，结果保留小数点后8位，其余部分舍弃
// 1 <= n <= 3000
// 1 <= m <= 10000
// -10^7 <= 边权 <= 10^7
// 测试链接 : https://www.luogu.com.cn/problem/P3199
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
// 注：成员名 next 与 std::next 同名不影响编译，类作用域优先，故沿用原名字。
struct Code04_MinimumAverageCircle {

    static const int MAXN = 3001;

    static const int MAXM = 10001;

    static constexpr double MAXE = 1e7;

    static constexpr double sml = 1e-9;

    // 链式前向星
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static double weight[MAXM];

    inline static int cnt;

    // dfs判断负环，每个点的累积边权
    inline static double value[MAXN];

    // dfs判断负环，每个点是否是递归路径上的点
    inline static bool path[MAXN];

    inline static int n, m;

    static void prepare() {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
    }

    static void addEdge(int u, int v, double w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    // 所有边都减去x，返回图中是否存在负环
    static bool check(double x) {
        fill(value + 1, value + n + 1, 0.0);
        fill(path + 1, path + n + 1, false);
        return dfs(0, x);
    }

    // 其实就是spfa的递归版，时间复杂度O(n * m)
    static bool dfs(int u, double x) {
        if (u == 0) {
            // 认为0号点是超级源点，具有通往所有点的有向边
            for (int i = 1; i <= n; i++) {
                if (dfs(i, x)) {
                    return true;
                }
            }
        } else {
            path[u] = true;
            for (int e = head[u]; e != 0; e = next[e]) {
                int v = to[e];
                double w = weight[e] - x;
                // 只有v的累积边权变小，才会递归，非常强的剪枝
                // 如果递归路径回到v，并且此时是v的累积边权更小的情况，说明遇到了负环
                // 或者后续递归找到了负环
                // 直接返回true
                if (value[v] > value[u] + w) {
                    value[v] = value[u] + w;
                    if (path[v] || dfs(v, x)) {
                        return true;
                    }
                }
            }
            path[u] = false;
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    using S = Code04_MinimumAverageCircle;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double d;
    cin >> d;
    S::n = (int)d;
    cin >> d;
    S::m = (int)d;
    S::prepare();
    for (int i = 1; i <= S::m; i++) {
        cin >> d;
        int u = (int)d;
        cin >> d;
        int v = (int)d;
        cin >> d;
        double w = d;
        S::addEdge(u, v, w);
    }
    double l = -S::MAXE, r = S::MAXE, x, ans = 0;
    while (l < r && r - l >= S::sml) {
        x = (l + r) / 2;
        if (S::check(x)) {
            r = x - S::sml;
        } else {
            ans = x;
            l = x + S::sml;
        }
    }
    printf("%.8f\n", ans);
    cout.flush();
    return 0;
}
#endif