// ============================================================
// 第 075 集【必备】背包dp-多重背包、混合背包  ·  Code04_BoundedKnapsackWithMonotonicQueue
// 题目：宝物筛选（多重背包，单调队列优化）
//   一共有 n 种货物，背包容量为 t，每种货物的价值 v[i]、重量 w[i]、数量 c[i] 都给出，
//   返回选择货物不超过背包容量的情况下，能得到的最大价值。
// 题目链接：https://www.luogu.com.cn/problem/P1776
// 原文件  ：src/class075/Code04_BoundedKnapsackWithMonotonicQueue.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_BoundedKnapsackWithMonotonicQueue.cpp -o Code04
// 说明    ：ACM 模式，提交洛谷时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 多重背包单调队列优化
// 宝物筛选
// 一共有n种货物, 背包容量为t
// 每种货物的价值(v[i])、重量(w[i])、数量(c[i])都给出
// 请返回选择货物不超过背包容量的情况下，能得到的最大的价值
// 测试链接 : https://www.luogu.com.cn/problem/P1776
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code04_BoundedKnapsackWithMonotonicQueue {

    static const int MAXN = 101;
    static const int MAXW = 40001;

    inline static int v[MAXN];
    inline static int w[MAXN];
    inline static int c[MAXN];
    inline static int dp[MAXW];
    inline static int queue[MAXW];

    inline static int l, r;

    inline static int n, t;

    // 严格位置依赖的动态规划 + 单调队列优化枚举
    // 备注：成员数组名 queue 与 std::queue 同名，但类作用域查找优先，queue[l] 仍然指成员数组。
    static int compute1() {
        vector<vector<int>> dp(n + 1, vector<int>(t + 1, 0));
        for (int i = 1; i <= n; i++) {
            // 同余分组
            for (int mod = 0; mod <= min(t, w[i] - 1); mod++) {
                l = r = 0;
                for (int j = mod; j <= t; j += w[i]) {
                    while (l < r && value1(dp, i, queue[r - 1]) <= value1(dp, i, j)) {
                        r--;
                    }
                    queue[r++] = j;
                    if (queue[l] == j - w[i] * (c[i] + 1)) {
                        l++;
                    }
                    dp[i][j] = value1(dp, i, queue[l]) + j / w[i] * v[i];
                }
            }
        }
        return dp[n][t];
    }

    // 当前来到i号货物，需要j位置的指标，返回指标值
    static int value1(vector<vector<int>>& dp, int i, int j) {
        return dp[i - 1][j] - j / w[i] * v[i];
    }

    // 空间压缩的动态规划 + 单调队列优化枚举
    // 因为求dp[i][j]时需要上一行左侧的若干格子
    // 所以做空间压缩时，每一行需要从右往左求
    // 以此来保证左侧的格子还没有更新，还是"上一行"的状况
    static int compute2() {
        for (int i = 1; i <= n; i++) {
            for (int mod = 0; mod <= min(t, w[i] - 1); mod++) {
                l = r = 0;
                // 先把c[i]个的指标进入单调队列
                for (int j = t - mod, cnt = 1; j >= 0 && cnt <= c[i]; j -= w[i], cnt++) {
                    while (l < r && value2(i, queue[r - 1]) <= value2(i, j)) {
                        r--;
                    }
                    queue[r++] = j;
                }
                for (int j = t - mod, enter = j - w[i] * c[i]; j >= 0; j -= w[i], enter -= w[i]) {
                    // 窗口进入enter位置的指标
                    if (enter >= 0) {
                        while (l < r && value2(i, queue[r - 1]) <= value2(i, enter)) {
                            r--;
                        }
                        queue[r++] = enter;
                    }
                    // 计算dp[i][j]
                    dp[j] = value2(i, queue[l]) + j / w[i] * v[i];
                    // 窗口弹出j位置的指标
                    if (queue[l] == j) {
                        l++;
                    }
                }
            }
        }
        return dp[t];
    }

    // 当前来到i号货物，需要j位置的指标，返回指标值
    static int value2(int i, int j) {
        return dp[j] - j / w[i] * v[i];
    }

    // 原 Java main 的输入输出逻辑（抽成 run 便于 tests.cpp 直接喂字符串输入）
    static void run(istream& in, ostream& out) {
        while (in >> n) {
            in >> t;
            for (int i = 1; i <= n; i++) {
                in >> v[i] >> w[i] >> c[i];
            }
            out << compute2() << '\n';
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code04_BoundedKnapsackWithMonotonicQueue::run(cin, cout);
    return 0;
}
#endif