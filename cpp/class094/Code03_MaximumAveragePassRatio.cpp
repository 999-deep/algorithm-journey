// ============================================================
// 第 094 集【必备】贪心经典题目专题6  ·  Code03_MaximumAveragePassRatio
// 题目：最大平均通过率（LeetCode 1792）
//   有两个二维数组含义的 classes[i] = [pass_i, total_i]，
//   还有 extraStudents 个一定能考过的学生，每人必须安排进一个班，
//   让「所有班级通过率之和 / 班级数」最大，返回这个最大平均通过率。
// 题目链接：https://leetcode.cn/problems/maximum-average-pass-ratio/
// 原文件  ：src/class094/Code03_MaximumAveragePassRatio.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MaximumAveragePassRatio.cpp -o Code03
// ============================================================
// 【提交格式】LeetCode 模式：提交时把类名 Code03_MaximumAveragePassRatio 改成 Solution。
//   本文件为了能被 tests.cpp 和其它题一起 include，主类保留原名。
// 【思路】贪心：每来一个天才，就塞给「边际收益最大」的班级。
//   班级 (a, b) 再来一人的收益 = (a+1)/(b+1) - a/b，
//   把这些收益放进大根堆，每次取出最大的那个班更新，再算新的收益塞回去。
//   为什么对：同一个班的边际收益随人数增加而严格变小
//   （(b-a)/(b(b+1)) 单调递减），于是每个班是一条递减序列，
//   反复取「所有序列当前队头」的最大值，等价于多路归并取前 m 大，必然最优。
// 【C++ 移植要点】Java 的 PriorityQueue<double[]> + 自定义 Comparator →
//   std::priority_queue<array<double,3>, ..., cmp>，cmp 用 c1[2] < c2[2]
//   得到大根堆（Java 里返回 -1 表示 c1 优先，等价于 c1[2] 更大者先出）。
//   相等的收益谁先出都无所谓，最终通过率之和相同。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MaximumAveragePassRatio {

    // 大根堆：按第三维（再来一人的收益）从大到小
    struct Cmp {
        bool operator()(const array<double, 3>& c1, const array<double, 3>& c2) const {
            return c1[2] < c2[2];
        }
    };

    static double maxAverageRatio(vector<vector<int>>& classes, int m) {
        int n = (int)classes.size();
        // double[] c1 : {a, b, c}
        // a : c1班级有多少人通过
        // b : c1班级总人数
        // c : 如果再来一人，c1班级通过率提升多少，(a+1)/(b+1) - a/b
        // 通过率提升的大根堆
        priority_queue<array<double, 3>, vector<array<double, 3>>, Cmp> heap;
        // n * logn
        for (const vector<int>& c : classes) {
            double a = c[0];
            double b = c[1];
            heap.push({a, b, (a + 1) / (b + 1) - a / b});
        }
        // 天才一个一个分配
        // m * logn
        while (m-- > 0) {
            array<double, 3> cur = heap.top();
            heap.pop();
            double a = cur[0] + 1;
            double b = cur[1] + 1;
            heap.push({a, b, (a + 1) / (b + 1) - a / b});
        }
        // 计算通过率累加和
        double ans = 0;
        while (!heap.empty()) {
            array<double, 3> cur = heap.top();
            heap.pop();
            ans += cur[0] / cur[1];
        }
        // 返回最大平均通过率
        return ans / n;
    }
};

#ifndef NO_MAIN
// 本地自测入口（LeetCode 原题没有 main）：n、extraStudents，再读 n 行 pass total
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }
    vector<vector<int>> classes(n, vector<int>(2));
    for (int i = 0; i < n; i++) {
        cin >> classes[i][0] >> classes[i][1];
    }
    cout.setf(ios::fixed);
    cout << setprecision(5) << Code03_MaximumAveragePassRatio::maxAverageRatio(classes, m) << "\n";
    return 0;
}
#endif