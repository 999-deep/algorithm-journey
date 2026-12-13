// ============================================================
// 第 127 集【扩展】动态规划优化专题1-优化尝试和状态设计-上  ·  Code03_MultiplyPositiveNegative2
// 题目：相乘为正或负的子数组数量（Codeforces 1215B 在线评测版）
//   输出格式与 CF 一致：先输出"乘积为负的子数组个数"，再输出"乘积为正的个数"。
// 题目链接：https://codeforces.com/problemset/problem/1215/B
// 原文件  ：src/class127/Code03_MultiplyPositiveNegative2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MultiplyPositiveNegative2.cpp -o Code03_2
// 提交时把类名改成 Main（本题为 ACM 模式）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 感谢热心的同学，找到了题目3的在线测试
// 测试链接 : https://codeforces.com/problemset/problem/1215/B
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code03_MultiplyPositiveNegative2 {

    static const int MAXN = 200001;

    inline static int n;

    inline static int arr[MAXN];

    // 结果可能很大，所以用long类型
    inline static long long ans1, ans2;

    static void compute() {
        int cnt[2];
        cnt[0] = 1;
        cnt[1] = 0;
        ans1 = ans2 = 0;
        for (int i = 1, cur = 0; i <= n; i++) {
            cur ^= arr[i] > 0 ? 0 : 1;
            ans1 += cnt[cur];
            ans2 += cnt[cur ^ 1];
            cnt[cur]++;
        }
    }
};

#ifndef NO_MAIN
int main() {
    if (scanf("%d", &Code03_MultiplyPositiveNegative2::n) != 1) return 0;
    for (int i = 1; i <= Code03_MultiplyPositiveNegative2::n; i++) {
        scanf("%d", &Code03_MultiplyPositiveNegative2::arr[i]);
    }
    Code03_MultiplyPositiveNegative2::compute();
    // CF 1215B 要求先输出负数个数，再输出正数个数
    printf("%lld %lld\n", Code03_MultiplyPositiveNegative2::ans2,
           Code03_MultiplyPositiveNegative2::ans1);
    return 0;
}
#endif