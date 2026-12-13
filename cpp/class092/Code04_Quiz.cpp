// ============================================================
// 第 092 集【必备】贪心经典题目专题4  ·  Code04_Quiz
// 题目：知识竞赛（牛客）
//   每人有推理能力 ai、阅读能力 bi，选两人，能力为各自平均值，
//   最大化两人较弱一方面的能力，输出该值（保留一位小数）。
// 题目链接：https://www.nowcoder.com/practice/2a9089ea7e5b474fa8f688eae76bc050
// 原文件  ：src/class092/Code04_Quiz.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Quiz.cpp -o Code04
// 提交时把类名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_Quiz {

    static const int MAXN = 200001;

    // 原 Java 是 int[MAXN][2]，为了能用 std::sort 直接排序，这里用 std::array
    inline static array<int, 2> nums[MAXN];

    inline static int n;

    static int compute() {
        sort(nums, nums + n, [](const array<int, 2>& a, const array<int, 2>& b) {
            return abs(a[0] - a[1]) < abs(b[0] - b[1]);
        });
        int maxA = nums[0][0]; // 左边最大的推理能力
        int maxB = nums[0][1]; // 左边最大的阅读能力
        // 原版用 int 累加；两数之和最大 2*10^9，接近 int 上限，这里用 long long 承接后再转回
        long long best = 0;
        for (int i = 1; i < n; i++) {
            if (nums[i][0] <= nums[i][1]) {
                best = max(best, (long long) maxA + nums[i][0]);
            } else {
                best = max(best, (long long) maxB + nums[i][1]);
            }
            maxA = max(maxA, nums[i][0]);
            maxB = max(maxB, nums[i][1]);
        }
        return (int) best;
    }
};

#ifndef NO_MAIN
int main() {
    while (cin >> Code04_Quiz::n) {
        int n = Code04_Quiz::n;
        for (int i = 0; i < n; i++) {
            cin >> Code04_Quiz::nums[i][0];
            cin >> Code04_Quiz::nums[i][1];
        }
        int ans = Code04_Quiz::compute();
        // 对应 Java 的 out.println((double) ans / 2)
        printf("%.1f\n", (double) ans / 2);
    }
    return 0;
}
#endif