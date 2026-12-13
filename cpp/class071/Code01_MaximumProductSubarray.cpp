// ============================================================
// 第 071 集【必备】子数组最大累加和问题与扩展-下  ·  Code01_MaximumProductSubarray
// 题目：乘积最大子数组
//   给你一个整数数组 nums，请你找出数组中乘积最大的非空连续子数组，
//   并返回该子数组所对应的乘积。
// 题目链接：https://leetcode.cn/problems/maximum-product-subarray/
// 原文件  ：src/class071/Code01_MaximumProductSubarray.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MaximumProductSubarray.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
//           原 java 没有 main，文件末尾的 main 只是本地自测（读 n 与数组）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MaximumProductSubarray {

    // 原 java 里是 double 强转 int，Java 的窄化转换是「饱和」语义：
    // 超出 int 范围得到 Integer.MAX_VALUE / MIN_VALUE，不报错。
    // C++ 的 (int) 强转超范围 double 是未定义行为，这里显式做一次饱和，
    // 保证和原 Java 行为一致（正常测试数据不会走到这里）。
    static int toInt(double x) {
        if (x >= 2147483647.0) {
            return INT_MAX;
        }
        if (x <= -2147483648.0) {
            return INT_MIN;
        }
        return (int)x;
    }

    // 原变量名是 min / max，和 std::min / std::max 撞名，
    // C++ 里改叫 mn / mx，其余逻辑与注释一字不改。
    static int maxProduct(const vector<int>& nums) {
        // 这节课讲完之后，测试数据又增加了
        // 用int类型的变量会让中间结果溢出
        // 所以改成用double类型的变量
        // 思路是不变的
        double ans = nums[0], mn = nums[0], mx = nums[0], curmin, curmax;
        for (int i = 1; i < (int)nums.size(); i++) {
            curmin = min((double)nums[i], min(mn * nums[i], mx * nums[i]));
            curmax = max((double)nums[i], max(mn * nums[i], mx * nums[i]));
            mn = curmin;
            mx = curmax;
            ans = max(ans, mx);
        }
        return toInt(ans);
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        cout << Code01_MaximumProductSubarray::maxProduct(a) << '\n';
    }
    return 0;
}
#endif