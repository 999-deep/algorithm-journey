// ============================================================
// 第 093 集【必备】贪心经典题目专题5  ·  Code04_CrossRiver
// 题目：过河问题（洛谷 P1809）
//   n 人在西岸，船一次最多乘两人。船上有一个人时，过河时间等于
//   这个人的时间；有两个人时，等于两人时间的最大值。求所有人
//   都到东岸的最少总时间。
// 题目链接：https://www.luogu.com.cn/problem/P1809
// 原文件  ：src/class093/Code04_CrossRiver.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_CrossRiver.cpp -o Code04
// ============================================================
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过
//
// 【C++ 移植 · 修正原版溢出】
// 原版 nums / dp / minCost 的返回类型都是 int。
// 但洛谷 P1809 的数据范围是 4 <= n <= 1e5、1 <= ti <= 1e7，
// 最坏答案约 2 * n * max(ti) = 2e12，远超 int 上限 2147483647。
// Java 的 int 会静默回绕，C++ 的有符号溢出是未定义行为。
// 所以这里把 nums、dp、minCost 全部改成 long long。
// 原版有溢出问题，这里改掉，原因见上。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_CrossRiver {

    static const int MAXN = 100001;

    inline static long long nums[MAXN];

    inline static long long dp[MAXN];

    inline static int n;

    static long long minCost() {
        sort(nums, nums + n);
        if (n >= 1) {
            dp[0] = nums[0];
        }
        if (n >= 2) {
            dp[1] = nums[1];
        }
        if (n >= 3) {
            dp[2] = nums[0] + nums[1] + nums[2];
        }
        for (int i = 3; i < n; i++) {
            dp[i] = min(dp[i - 1] + nums[i] + nums[0], dp[i - 2] + nums[1] + nums[1] + nums[i] + nums[0]);
        }
        return dp[n - 1];
    }
};

#ifndef NO_MAIN
int main() {
    // 原版是 StreamTokenizer 读多组到 EOF，这里用 cin 的等价写法
    while (cin >> Code04_CrossRiver::n) {
        for (int i = 0; i < Code04_CrossRiver::n; i++) {
            cin >> Code04_CrossRiver::nums[i];
        }
        cout << Code04_CrossRiver::minCost() << "\n";
    }
    return 0;
}
#endif