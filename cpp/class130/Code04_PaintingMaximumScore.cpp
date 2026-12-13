// ============================================================
// 第 130 集【扩展】动态规划优化专题4-单调队列和单调栈优化 · Code04_PaintingMaximumScore
// 题目：粉刷木板的最大收益（POJ 1821 Fence）
//   一共有 n 个木板，每个木板长度为 1，最多粉刷一次，也可以不刷
//   一共有 m 个工人，每个工人用 (li, pi, si) 表示：
//     必须刷连续区域的木板，连续长度不超过 li
//     每刷一块木板可以得到 pi 的钱
//     刷的连续区域必须包含 si 位置的木板
//   返回所有工人最多能获得多少钱
// 题目链接：http://poj.org/problem?id=1821
// 原文件  ：src/class130/Code04_PaintingMaximumScore.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PaintingMaximumScore.cpp -o Code04
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_PaintingMaximumScore {

    static const int MAXN = 16001;
    static const int MAXM = 101;

    // workers[i] = {li, pi, si}
    // 原 Java 是 int[][]（内层是数组引用，可以整体交换），C++ 里用 array<int,3>
    // 才能让 std::sort 直接交换整行（裸的 int[3] 数组不可赋值）
    inline static array<int, 3> workers[MAXM];
    // dp[i][j] : 只考虑前 i 个工人（按 si 排序后），前 j 块木板的最大收益
    inline static int dp[MAXM][MAXN];
    inline static int queue[MAXN];
    inline static int l, r;

    inline static int n, m;

    static int compute() {
        // 按 si 升序排序，只排 1..m 这一段，和原 Java 的 Arrays.sort(workers, 1, m+1, ...) 一致
        sort(workers + 1, workers + m + 1,
             [](const array<int, 3>& a, const array<int, 3>& b) { return a[2] < b[2]; });
        for (int i = 1, li, pi, si; i <= m; i++) {
            li = workers[i][0];
            pi = workers[i][1];
            si = workers[i][2];
            l = r = 0;
            // 工人 i 刷的区间是 [j+1, 当前j]，要求 j < si 且 j >= si - li
            for (int j = max(0, si - li); j < si; j++) {
                while (l < r && value(i, pi, queue[r - 1]) <= value(i, pi, j)) {
                    r--;
                }
                queue[r++] = j;
            }
            for (int j = 1; j <= n; j++) {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                if (j >= si) {
                    // 窗口左端 j - li - 1 过期
                    if (l < r && queue[l] == j - li - 1) {
                        l++;
                    }
                    if (l < r) {
                        dp[i][j] = max(dp[i][j], value(i, pi, queue[l]) + pi * j);
                    }
                }
            }
        }
        return dp[m][n];
    }

    // 之前工人负责的区域以 j 号木板结尾时，返回指标的值
    static int value(int i, int pi, int j) {
        return dp[i - 1][j] - pi * j;
    }

    // poj 平台 java 版本较老，不支持 Lambda 表达式方式的比较器，需要自己定义
    // C++ 里直接用上面 sort 的 lambda 即可，这里保留原比较器的语义说明
    struct WorkerComparator {
        bool operator()(const array<int, 3>& o1, const array<int, 3>& o2) const {
            return o1[2] < o2[2];
        }
    };
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 Java 用 while(in.nextToken() != TT_EOF) 支持多组数据（POJ 上只有一组，但这么写更稳）
    while (cin >> Code04_PaintingMaximumScore::n >> Code04_PaintingMaximumScore::m) {
        for (int i = 1; i <= Code04_PaintingMaximumScore::m; i++) {
            cin >> Code04_PaintingMaximumScore::workers[i][0]
                >> Code04_PaintingMaximumScore::workers[i][1]
                >> Code04_PaintingMaximumScore::workers[i][2];
        }
        cout << Code04_PaintingMaximumScore::compute() << "\n";
    }
    return 0;
}
#endif