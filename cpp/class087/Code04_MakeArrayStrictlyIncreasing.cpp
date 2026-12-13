// ============================================================
// 第 087 集【必备】动态规划中根据数据量猜解法的技巧  ·  Code04_MakeArrayStrictlyIncreasing
// 题目：使数组严格递增的最小操作数（LeetCode 1187）
//   给你两个整数数组 arr1 和 arr2，返回使 arr1 严格递增所需要的最小操作数（可能为 0）
//   每一步操作：从 arr1 和 arr2 中各选一个索引 i、j，做 arr1[i] = arr2[j]
//   如果无法让 arr1 严格递增，返回 -1
//   1 <= arr1.length, arr2.length <= 2000，0 <= arr1[i], arr2[i] <= 10^9
// 题目链接：https://leetcode.cn/problems/make-array-strictly-increasing/
// 原文件  ：src/class087/Code04_MakeArrayStrictlyIncreasing.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MakeArrayStrictlyIncreasing.cpp -o Code04
// ============================================================
// 【提交格式】LeetCode 模式：提交时把类名 Code04_MakeArrayStrictlyIncreasing 改成 Solution。
//   本文件为了能被 tests.cpp 和其它题一起 include，主类保留原名。
// 【C++ 移植要点】
//   Java 的 Arrays.sort / Arrays.fill 换成 std::sort / std::fill；
//   Java 的 Integer.MIN_VALUE / MAX_VALUE 用 INT_MIN / INT_MAX 代替，比较逻辑不变。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_MakeArrayStrictlyIncreasing {

    static int makeArrayIncreasing1(vector<int> arr1, vector<int> arr2) {
        sort(arr2.begin(), arr2.end());
        int m = 1;
        for (int i = 1; i < (int)arr2.size(); i++) {
            if (arr2[i] != arr2[m - 1]) {
                arr2[m++] = arr2[i];
            }
        }
        int n = (int)arr1.size();
        vector<int> dp(n, -1);
        int ans = f1(arr1, arr2, n, m, 0, dp);
        return ans == INT_MAX ? -1 : ans;
    }

    // arr1 长度为 n，arr2 有效部分长度为 m
    // arr2 有效部分可以替换 arr1 中的数字
    // arr1[0..i-1] 已经严格递增且 arr1[i-1] 一定没有替换
    // 返回让 arr1 整体都严格递增，arr1[i...] 范围上还需要几次替换
    // 如果做不到，返回无穷大
    static int f1(vector<int>& arr1, vector<int>& arr2, int n, int m, int i, vector<int>& dp) {
        if (i == n) {
            return 0;
        }
        if (dp[i] != -1) {
            return dp[i];
        }
        // ans : 遍历所有的分支，所得到的最少的操作次数
        int ans = INT_MAX;
        // pre : 前一位的数字
        int pre = i == 0 ? INT_MIN : arr1[i - 1];
        // find : arr2 有效长度 m 的范围上，找到刚比 pre 大的位置
        int find = bs(arr2, m, pre);
        // 枚举 arr1[i...] 范围上，第一个不需要替换的位置 j
        for (int j = i, k = 0, next; j <= n; j++, k++) {
            if (j == n) {
                ans = min(ans, k);
            } else {
                // pre : 被 arr2 替换的前一位数字
                if (pre < arr1[j]) {
                    next = f1(arr1, arr2, n, m, j + 1, dp);
                    if (next != INT_MAX) {
                        ans = min(ans, k + next);
                    }
                }
                if (find != -1 && find < m) {
                    pre = arr2[find++];
                } else {
                    break;
                }
            }
        }
        dp[i] = ans;
        return ans;
    }

    // arr2[0..size-1] 范围上是严格递增的
    // 找到这个范围上 > num 的最左位置
    // 不存在返回 -1
    static int bs(vector<int>& arr2, int size, int num) {
        int l = 0, r = size - 1, m;
        int ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (arr2[m] > num) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    // 严格位置依赖的动态规划
    // 和方法 1 的思路没有区别
    // 甚至填写 dp 表的逻辑都保持一致
    static int makeArrayIncreasing2(vector<int> arr1, vector<int> arr2) {
        sort(arr2.begin(), arr2.end());
        int m = 1;
        for (int i = 1; i < (int)arr2.size(); i++) {
            if (arr2[i] != arr2[m - 1]) {
                arr2[m++] = arr2[i];
            }
        }
        int n = (int)arr1.size();
        vector<int> dp(n + 1, 0);
        for (int i = n - 1, ans, pre, find; i >= 0; i--) {
            ans = INT_MAX;
            pre = i == 0 ? INT_MIN : arr1[i - 1];
            find = bs(arr2, m, pre);
            for (int j = i, k = 0, next; j <= n; j++, k++) {
                if (j == n) {
                    ans = min(ans, k);
                } else {
                    if (pre < arr1[j]) {
                        next = dp[j + 1];
                        if (next != INT_MAX) {
                            ans = min(ans, k + next);
                        }
                    }
                    if (find != -1 && find < m) {
                        pre = arr2[find++];
                    } else {
                        break;
                    }
                }
            }
            dp[i] = ans;
        }
        return dp[0] == INT_MAX ? -1 : dp[0];
    }
};

#ifndef NO_MAIN
// 本地自测入口（LeetCode 原题没有 main）：
// 输入 n 个 arr1，再输入 m 个 arr2，输出两个版本的结果
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> arr1(n);
    for (int i = 0; i < n; i++) {
        cin >> arr1[i];
    }
    int m;
    cin >> m;
    vector<int> arr2(m);
    for (int i = 0; i < m; i++) {
        cin >> arr2[i];
    }
    cout << Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing1(arr1, arr2) << " "
         << Code04_MakeArrayStrictlyIncreasing::makeArrayIncreasing2(arr1, arr2) << "\n";
    return 0;
}
#endif