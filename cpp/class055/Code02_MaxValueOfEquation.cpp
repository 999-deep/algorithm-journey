// ============================================================
// 第 055 集【必备】单调队列-下  ·  Code02_MaxValueOfEquation
// 题目：满足不等式的最大值
//   给定按 x 升序排好的点集 points[i] = [xi, yi] 和整数 k，
//   求满足 |xi - xj| <= k 且 i < j 时 yi + yj + |xi - xj| 的最大值。
// 题目链接：https://leetcode.cn/problems/max-value-of-equation/
// 原文件  ：src/class055/Code02_MaxValueOfEquation.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MaxValueOfEquation.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 Code02_MaxValueOfEquation 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_MaxValueOfEquation {

    static const int MAXN = 100001;

    // [、i号点[x,y]、]
    //  h、t
    inline static int deque[MAXN][2];

    inline static int h, t;

    // 已知所有的点都是根据x值排序的！
    // 任何两个点，组成指标，要求 : 后x - 前x <= k
    // 返回最大指标
    static int findMaxValueOfEquation(vector<vector<int>>& points, int k) {
        h = t = 0;
        int n = (int)points.size();
        int ans = INT_MIN;
        for (int i = 0, x, y; i < n; i++) {
            // i号点是此时的点，当前的后面点，看之前哪个点的y-x值最大，x距离又不能超过k
            x = points[i][0];
            y = points[i][1];
            while (h < t && deque[h][0] + k < x) {
                // 单调队列头部的可能性过期了，头部点的x与当前点x的距离超过了k
                h++;
            }
            if (h < t) {
                ans = max(ans, x + y + deque[h][1] - deque[h][0]);
            }
            // i号点的x和y，该从尾部进入单调队列
            // 大 -> 小
            while (h < t && deque[t - 1][1] - deque[t - 1][0] <= y - x) {
                t--;
            }
            deque[t][0] = x;
            deque[t++][1] = y;
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读 n k，再读 n 行 x y（x 必须已升序），输出最大指标
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<vector<int>> points(n, vector<int>(2));
    for (int i = 0; i < n; i++) cin >> points[i][0] >> points[i][1];
    cout << Code02_MaxValueOfEquation::findMaxValueOfEquation(points, k) << '\n';
    return 0;
}
#endif