// ============================================================
// 第 127 集【扩展】动态规划优化专题1-优化尝试和状态设计-上  ·  Code02_FrogToSchool
// 题目：上学需要的最少跳跃能力（青蛙过河 · 往返 x 次）
//   0 是家、n 是学校，1~n-1 每块石头有高度 arr[i]，每次从石头起跳该石头高度减 1，
//   高度为 0 的石头不能再落。青蛙跳跃能力为 y（每次跳不超过 y），要往返 x 次，
//   问 y 至少是多少。
// 题目链接：https://www.luogu.com.cn/problem/P8775
// 原文件  ：src/class127/Code02_FrogToSchool.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_FrogToSchool.cpp -o Code02
// 提交时把类名改成 Main（本题为 ACM 模式）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 上学需要的最少跳跃能力
// 青蛙住在一条河边，家在0位置, 每天到河对岸的上学，学校在n位置
// 河里的石头排成了一条直线，青蛙每次跳跃必须落在一块石头或者岸上
// 给定一个长度为n-1的数组arr，表示1~n-1位置每块石头的高度数值
// 每次青蛙从一块石头起跳，这块石头的高度就会下降1
// 当石头的高度下降到0时，青蛙不能再跳到这块石头上，跳跃后使石头高度下降到0是允许的
// 青蛙一共需要去学校上x天课, 所以它需要往返x次，青蛙具有跳跃能力y, 它可以跳跃不超过y的距离
// 请问青蛙的跳跃能力至少是多少，才能用这些石头往返x次
// 1 <= n <= 10^5
// 1 <= arr[i] <= 10^4
// 1 <= x <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P8775
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有用例

// 保留原 Java 类名
struct Code02_FrogToSchool {

    static const int MAXN = 100001;

    inline static int arr[MAXN];

    inline static int n, x;

    static int compute() {
        int ans = 0;
        // 窗口[l,r)，左闭右开！左闭右开！左闭右开！
        // 窗口内的累加和是sum
        // 当r来到n+1位置，那么窗口一定无法继续右扩了，因为n位置有足够的高度
        long long sum = arr[1];
        for (int l = 1, r = 2; l <= n; l++) {
            while (sum < 2LL * x) {
                sum += arr[r++];
            }
            ans = max(ans, r - l);
            sum -= arr[l];
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 对应 Java 的 BufferedReader + StreamTokenizer
    if (scanf("%d %d", &Code02_FrogToSchool::n, &Code02_FrogToSchool::x) != 2) return 0;
    for (int i = 1; i < Code02_FrogToSchool::n; i++) {
        scanf("%d", &Code02_FrogToSchool::arr[i]);
    }
    // 认为学校所在的位置n，有足够的高度
    Code02_FrogToSchool::arr[Code02_FrogToSchool::n] = 2 * Code02_FrogToSchool::x;
    printf("%d\n", Code02_FrogToSchool::compute());
    return 0;
}
#endif