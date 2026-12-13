// ============================================================
// 第 094 集【必备】贪心经典题目专题6  ·  Code04_MinimumCostToHireWorkers
// 题目：雇佣 K 名工人的最低成本（LeetCode 857）
//   quality[i] 是工人 i 的工作质量，wage[i] 是他期望的最低工资。
//   雇佣 k 人组成工资组时，每人的工资按「自己的质量 / 组内质量总和的比例」发，
//   且每人都不能低于自己的期望工资，求满足条件的最小总工资。
// 题目链接：https://leetcode.cn/problems/minimum-cost-to-hire-k-workers/
// 原文件  ：src/class094/Code04_MinimumCostToHireWorkers.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MinimumCostToHireWorkers.cpp -o Code04
// ============================================================
// 【提交格式】LeetCode 模式：提交时把类名 Code04_MinimumCostToHireWorkers 改成 Solution。
//   本文件为了能被 tests.cpp 和其它题一起 include，主类保留原名。
// 【思路】对每个工人算比例 ratio = wage / quality。若一组人里比例最大的是 r，
//   那么总工资 = r * (这组人的质量之和)，且这个 r 由组内「最贵」的人决定。
//   于是按 ratio 升序扫，假设当前人就是组内比例最大的那个，
//   只需要在它前面的人里挑质量最小的 k 个（大根堆维护前 k 小质量之和），
//   答案 = min(答案, 质量之和 * 当前 ratio)。
// 【C++ 移植要点】Java 的 Employee[] + Arrays.sort(comparator) →
//   std::vector<Employee> + std::sort(lambda)；大根堆用
//   priority_queue<int>（默认就是大根堆），求和用 int 即可
//   （n <= 10^4、quality <= 10^4，总和不超过 10^8）。
//   排序比较器写成 a.ratio < b.ratio，保证严格弱序（原 Java 写成 <= 也能过，
//   但 C++ 的 std::sort 要求严格弱序，相等时必须返回 false）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_MinimumCostToHireWorkers {

    struct Employee {
        double ratio; // 薪水 / 质量的比例
        int quality;

        Employee(double r, int q) {
            ratio = r;
            quality = q;
        }
    };

    static double mincostToHireWorkers(vector<int>& quality, vector<int>& wage, int k) {
        int n = (int)quality.size();
        vector<Employee> employees;
        employees.reserve(n);
        for (int i = 0; i < n; i++) {
            employees.push_back(Employee((double)wage[i] / quality[i], quality[i]));
        }
        // 根据比例排序，比例小的在前，比例大的在后
        sort(employees.begin(), employees.end(),
             [](const Employee& a, const Employee& b) { return a.ratio < b.ratio; });
        // 大根堆，用来收集最小的前k个质量数值
        priority_queue<int> heap;
        // 堆里，最小的前k个质量数值，总和是多少
        int qualitySum = 0;
        double ans = DBL_MAX;
        for (int i = 0, curQuality; i < n; i++) {
            curQuality = employees[i].quality;
            if ((int)heap.size() < k) { // 堆没满
                qualitySum += curQuality;
                heap.push(curQuality);
                if ((int)heap.size() == k) {
                    ans = min(ans, qualitySum * employees[i].ratio);
                }
            } else { // 堆满了
                if (heap.top() > curQuality) {
                    qualitySum += curQuality - heap.top();
                    heap.pop();
                    heap.push(curQuality);
                    ans = min(ans, qualitySum * employees[i].ratio);
                }
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 本地自测入口（LeetCode 原题没有 main）：n、k，再读 n 行 quality wage
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) {
        return 0;
    }
    vector<int> quality(n), wage(n);
    for (int i = 0; i < n; i++) {
        cin >> quality[i] >> wage[i];
    }
    cout.setf(ios::fixed);
    cout << setprecision(5)
         << Code04_MinimumCostToHireWorkers::mincostToHireWorkers(quality, wage, k) << "\n";
    return 0;
}
#endif