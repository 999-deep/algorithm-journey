// ============================================================
// 第 138 集【扩展】01分数规划  ·  Other4
// 题目：最小圈（最优比率环）——固定 60 次二分版本
// 题目链接：https://www.luogu.com.cn/problem/P3199
// 原文件  ：src/class138/Other4.java
// 编译    ：g++ -std=c++17 -O2 -Wall Other4.cpp -o Other4
// ============================================================
// 题目4，最小圈，另一种二分的写法
// 思路是不变的，二分的写法多种多样
// 代码中打注释的位置，就是更简单的二分逻辑，其他代码没有变化
// 测试链接 : https://www.luogu.com.cn/problem/P3199
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Other4 {

    static const int MAXN = 3001;

    static const int MAXM = 10001;

    static constexpr double MAXE = 1e7;

    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static double weight[MAXM];

    inline static int cnt;

    inline static double value[MAXN];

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

    static bool check(double x) {
        fill(value + 1, value + n + 1, 0.0);
        fill(path + 1, path + n + 1, false);
        return dfs(0, x);
    }

    static bool dfs(int u, double x) {
        if (u == 0) {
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
    using S = Other4;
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
    double l = -S::MAXE, r = S::MAXE, x;
    // 二分进行60次，足够达到题目要求的精度
    // 二分完成后，l就是答案
    for (int i = 1; i <= 60; i++) {
        x = (l + r) / 2;
        if (S::check(x)) {
            r = x;
        } else {
            l = x;
        }
    }
    printf("%.8f\n", l);
    cout.flush();
    return 0;
}
#endif