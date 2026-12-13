// ============================================================
// 第 063 集【必备】双向广搜  ·  Code04_PartitionMinimizeDifference
// 题目：将数组分成两个数组并最小化数组和的差
//   这道题课上没讲，其实就是题目3加上了选取数字个数的限制
//   比如一共30个数，分配到两个部分
//   要求每个部分都是15个数，并且做到累加和差值最小
//   那么就是题目3的代码，加上个数的考虑就可以，以下代码提交可以直接通过
// 题目链接：https://leetcode.cn/problems/partition-array-into-two-arrays-to-minimize-sum-difference/
// 原文件  ：src/class063/Code04_PartitionMinimizeDifference.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PartitionMinimizeDifference.cpp -o Code04
// 提交 LeetCode 时把结构体名 Code04_PartitionMinimizeDifference 改成 Solution
// （原 java 里就是一个内嵌的 class Solution）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（原 java 是 Code04 内嵌 class Solution，这里平铺成同名 struct）
struct Code04_PartitionMinimizeDifference {

    static const int MAXK = 16;
    static const int MAXS = 1 << 15;

    // siz[k] : 选了k个数的情况下，一共有多少个累加和
    inline static int lsiz[MAXK];
    inline static int rsiz[MAXK];

    // sum[k][...] : 选了k个数的情况下，收集的每个累加和都是什么
    // 到底有几个累加和？就是siz[k]的数量
    inline static int lsum[MAXK][MAXS];
    inline static int rsum[MAXK][MAXS];

    static int minimumDifference(vector<int> nums) {
        int m = (int)nums.size();
        int n = m >> 1;
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }
        // 排序只是为了递归收集时压缩相同数字，常数优化
        sort(nums.begin(), nums.end());
        std::fill(lsiz, lsiz + n + 1, 0);
        std::fill(rsiz, rsiz + n + 1, 0);
        collect(nums, 0, n, 0, 0, lsum, lsiz);
        collect(nums, n, m, 0, 0, rsum, rsiz);
        for (int i = 0; i <= n; i++) {
            sort(lsum[i], lsum[i] + lsiz[i]);
            sort(rsum[i], rsum[i] + rsiz[i]);
        }
        long long ans = LLONG_MAX;
        for (int k = 0; k <= n; k++) {
            int need = n - k;
            for (int i = 0, j = rsiz[need] - 1; i < lsiz[k]; i++) {
                while (j > 0 && llabs((long long)sum - 2LL * (lsum[k][i] + rsum[need][j - 1])) <=
                                        llabs((long long)sum - 2LL * (lsum[k][i] + rsum[need][j]))) {
                    j--;
                }
                ans = std::min(ans, llabs((long long)sum - 2LL * (lsum[k][i] + rsum[need][j])));
            }
        }
        return (int)ans;
    }

    static void collect(const vector<int>& nums, int i, int end, int s, int c, int sum[][MAXS], int* siz) {
        if (i == end) {
            sum[c][siz[c]++] = s;
        } else {
            int j = i + 1;
            while (j < end && nums[j] == nums[i]) {
                j++;
            }
            for (int k = 0; k <= j - i; k++) {
                collect(nums, j, end, s + k * nums[i], c + k, sum, siz);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 本集 Code04 是 LeetCode 模式，没有原 main；
    // 这里给一个便于本地手测的输入格式：
    //   m / 然后 m 个整数（m 必须是偶数）
    // 输出分成两个 m/2 元数组后的最小和差。
    int m;
    if (!(cin >> m)) {
        return 0;
    }
    vector<int> nums(m);
    for (int i = 0; i < m; i++) {
        cin >> nums[i];
    }
    cout << Code04_PartitionMinimizeDifference::minimumDifference(nums) << "\n";
    return 0;
}
#endif