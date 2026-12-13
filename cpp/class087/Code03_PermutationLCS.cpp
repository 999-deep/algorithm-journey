// ============================================================
// 第 087 集【必备】动态规划中根据数据量猜解法的技巧  ·  Code03_PermutationLCS
// 题目：两个排列的最长公共子序列长度（洛谷 P1439）
//   给出由 1~n 这些数字组成的两个排列，求它们的最长公共子序列长度
//   n <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P1439
// 原文件  ：src/class087/Code03_PermutationLCS.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_PermutationLCS.cpp -o Code03
// ============================================================
// 【提交格式】洛谷 ACM 模式，提交时把类名 Code03_PermutationLCS 改成 Main 即可。
// 【思路】两个都是排列，公共子序列的长度 O(n^2) 的 LCS 撑不住 10^5。
//   把 a 里每个值的位置记下来，则 b 里每个值换成它在 a 里的下标，
//   问题等价于求这个下标序列的 LIS，O(n log n)。
// 【C++ 移植要点】类内静态数组改用 inline static（C++17），其余逐行对应。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_PermutationLCS {

    static const int MAXN = 100001;

    inline static int a[MAXN];
    inline static int b[MAXN];
    inline static int where[MAXN];
    inline static int ends[MAXN];

    inline static int n;

    static int compute() {
        for (int i = 0; i < n; i++) {
            where[a[i]] = i;
        }
        for (int i = 0; i < n; i++) {
            b[i] = where[b[i]];
        }
        return lis();
    }

    // 讲解 072 - 最长递增子序列及其扩展
    static int lis() {
        int len = 0;
        for (int i = 0, find; i < n; i++) {
            find = bs(len, b[i]);
            if (find == -1) {
                ends[len++] = b[i];
            } else {
                ends[find] = b[i];
            }
        }
        return len;
    }

    // ends[0..len-1] 上找 >= num 的最左位置，不存在返回 -1
    static int bs(int len, int num) {
        int l = 0, r = len - 1, m, ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (ends[m] >= num) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的输入输出处理：一直读到 EOF，多组数据
    // 这是输入输出处理效率很高的写法
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code03_PermutationLCS::n) {
        int n = Code03_PermutationLCS::n;
        for (int i = 0; i < n; i++) {
            cin >> Code03_PermutationLCS::a[i];
        }
        for (int i = 0; i < n; i++) {
            cin >> Code03_PermutationLCS::b[i];
        }
        cout << Code03_PermutationLCS::compute() << "\n";
    }
    return 0;
}
#endif