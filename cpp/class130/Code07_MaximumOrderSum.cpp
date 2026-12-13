// ============================================================
// 第 130 集【扩展】动态规划优化专题4-单调队列和单调栈优化 · Code07_MaximumOrderSum
// 题目：子数组最大变序和（大厂笔试题，对数器验证）
//   给定长度为 n 的数组 arr，变序和定义：每个值都可以减小或不变，
//   但必须把整体变成严格升序，所有方案中能得到的最大累加和叫变序和
//   比如 [1,100,7] 变序和 14（变 [1,6,7]）；[5,4,9] 变序和 16（变 [3,4,9]）
//   返回 arr 所有子数组的变序和中最大的那个
// 题目链接：无（来自真实大厂笔试，用对数器验证）
// 原文件  ：src/class130/Code07_MaximumOrderSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_MaximumOrderSum.cpp -o Code07
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_MaximumOrderSum {

    // 暴力方法
    // 为了验证
    // 时间复杂度 O(n * v)
    static long long maxSum1(vector<int>& arr) {
        int n = (int)arr.size();
        int mx = 0;
        for (int num : arr) {
            mx = max(mx, num);
        }
        long long ans = 0;
        vector<vector<long long>> dp(n, vector<long long>(mx + 1, -1));
        for (int i = 0; i < n; i++) {
            ans = max(ans, f1(arr, i, arr[i], dp));
        }
        return ans;
    }

    // 暴力方法
    // 为了验证
    // 子数组一定要以 i 位置结尾，并且 i 位置变成的数字不能大于 p 的情况下
    // 返回子数组的最大变序和
    static long long f1(vector<int>& arr, int i, int p, vector<vector<long long>>& dp) {
        if (p <= 0 || i == -1) {
            return 0;
        }
        if (dp[i][p] != -1) {
            return dp[i][p];
        }
        int cur = min(arr[i], p);
        long long next = f1(arr, i - 1, cur - 1, dp);
        long long ans = (long long)cur + next;
        dp[i][p] = ans;
        return cur + next;
    }

    // 正式方法
    // 时间复杂度 O(n)
    static long long maxSum2(vector<int>& arr) {
        int n = (int)arr.size();
        vector<int> stack_(n);
        int size = 0;
        vector<long long> dp(n);
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            int curIdx = i;
            int curVal = arr[curIdx];
            while (curVal > 0 && size > 0) {
                int topIdx = stack_[size - 1];
                int topVal = arr[topIdx];
                if (topVal >= curVal) {
                    size--;
                } else {
                    int idxDiff = curIdx - topIdx;
                    int valDiff = curVal - topVal;
                    if (valDiff >= idxDiff) {
                        dp[i] += sum(curVal, idxDiff) + dp[topIdx];
                        curVal = 0;
                        curIdx = 0;
                        break;
                    } else {
                        dp[i] += sum(curVal, idxDiff);
                        curVal -= idxDiff;
                        curIdx = topIdx;
                        size--;
                    }
                }
            }
            if (curVal > 0) {
                dp[i] += sum(curVal, curIdx + 1);
            }
            stack_[size++] = i;
            ans = max(ans, dp[i]);
        }
        return ans;
    }

    // 最大值从 max 开始，往下一共有 n 项，只要正数的部分，返回累加和
    static long long sum(int max, int n) {
        n = min(max, n);
        return (((long long)max * 2 - n + 1) * n) / 2;
    }

    // 为了验证
    static vector<int> randomArray(int n, int v) {
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = (int)((double)rand() / ((double)RAND_MAX + 1) * v);
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 原 Java 的 main 就是对数器：小数据对拍 + 大数据性能测试
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    srand((unsigned)time(nullptr));
    using T = Code07_MaximumOrderSum;

    int n = 100;
    int v = 100;
    // 原 Java 是 50000 轮，C++ 里降到 20000 轮，保证单次编译验证的耗时可控
    int testTimes = 20000;
    cout << "功能测试开始" << "\n";
    for (int i = 0; i < testTimes; i++) {
        int size = (int)((double)rand() / ((double)RAND_MAX + 1) * n) + 1;
        vector<int> arr = T::randomArray(size, v);
        long long ans1 = T::maxSum1(arr);
        long long ans2 = T::maxSum2(arr);
        if (ans1 != ans2) {
            cout << "出错了!" << "\n";
        }
    }
    cout << "功能测试结束" << "\n";

    cout << "性能测试开始" << "\n";
    n = 1000000;
    v = 1000000;
    cout << "数组长度 : " << n << "\n";
    cout << "数值范围 : " << v << "\n";
    vector<int> arr = T::randomArray(n, v);
    clock_t start = clock();
    T::maxSum2(arr);
    clock_t end = clock();
    cout << "运行时间 : " << (long long)(end - start) * 1000 / CLOCKS_PER_SEC << " 毫秒" << "\n";
    cout << "性能测试结束" << "\n";
    return 0;
}
#endif