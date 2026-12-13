// ============================================================
// 第 094 集【必备】贪心经典题目专题6  ·  Code06_CookingPlan
// 题目：烹调方案（洛谷 P1417）
//   n 个食材、m 秒加工时间，只能串行加工；
//   第 i 个食材初始美味度 a[i]、每秒衰减 b[i]、加工耗时 c[i]，
//   在 t 时刻开始加工它，得到的美味度 = a[i] - t * b[i]。
//   求 m 秒内能获得的最大美味度总和。1 <= n <= 50，其余数据 <= 10^5。
// 题目链接：https://www.luogu.com.cn/problem/P1417
// 原文件  ：src/class094/Code06_CookingPlan.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_CookingPlan.cpp -o Code06
// ============================================================
// 【提交格式】ACM 模式（洛谷），提交时把类名 Code06_CookingPlan 改成 "Main" 即可直接通过。
// 【说明】课上没有讲这个题，它是题目 5「砍树」的平替：
//   砍树题现在收费、验证困难，而这一题的贪心排序思路和砍树完全同构。
//
// 本题的分析过程
// 假设当前来到s时刻，食材x和食材y，必须选择一个先加工
// 选择1，先加工x，后加工y，获得食材x的美味时刻是s，y的时刻是s + c[x]
// 选择1的美味度 = a[x] - s * b[x] + a[y] - (s + c[x]) * b[y]
//             = a[x] - s * b[x] + a[y] - s * b[y] - c[x] * b[y]
//
// 选择2，先加工y，后加工x，获得食材y的美味时刻是s，x的时刻是s + c[y]
// 选择2的美味度 = a[y] - s * b[y] + a[x] - (s + c[y]) * b[x]
//             = a[y] - s * b[y] + a[x] - s * b[x] - c[y] * b[x]
//
// 选择1和选择2的公共部分 = a[x] + a[y] - s * b[x] - s * b[y]，记为common
// 选择1 = common - c[x] * b[y]
// 选择2 = common - c[y] * b[x]
// 也就是说，如果c[x] * b[y] <= c[y] * b[x]，先选食材x，否则先选食材y
// 于是排序策略搞定了，剩下就和题目5一样了，01背包的解法，并且可以空间压缩
// 代码如下
// 【C++ 移植要点】比较器里的 c[x] * b[y] 必须用 long long（10^5 * 10^5 = 10^10 会爆 int），
//   所以 FoodCmp 的乘法两侧都强转 long long；dp 用 long long 存，
//   dp[j] 的 -1 表示「凑不出恰好 j 秒」的不可达状态。
//   Java 的 FastReader（手写字节流读入）在这里用关闭同步的 cin 代替，读入顺序不变。
// 【口径说明】洛谷原题写的是「在 t 时刻**完成**第 i 样食材，得到 a_i - t * b_i」，
//   所以代码里的 `a - j * b` 中 j 是完成时刻，代码是对的。
//   上面那段交换论证把 s 当成「开始加工时刻」来写，两者相差
//   -c[x]*b[x] - c[y]*b[y]，是与先后顺序无关的常数，排序结论完全一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_CookingPlan {

    struct Food {
        int a, b, c;

        Food(int x, int y, int z) {
            a = x;
            b = y;
            c = z;
        }

        Food() : a(0), b(0), c(0) {}
    };

    // 原 Java 的 compare 在「两边相等」时也返回 -1，不属于严格弱序；
    // C++ 的 std::sort 要求严格弱序，故这里用 <。
    // 相等的两种食材谁先谁后收益完全相同（common - c[x]*b[y] == common - c[y]*b[x]），不影响答案。
    struct FoodCmp {
        bool operator()(const Food& x, const Food& y) const {
            return (long long)x.c * (long long)y.b < (long long)y.c * (long long)x.b;
        }
    };

    static const int MAXN = 51;
    static const int MAXM = 100001;
    inline static int n, m;
    inline static Food food[MAXN];
    inline static long long dp[MAXM];

    static long long compute() {
        sort(food + 1, food + n + 1, FoodCmp());
        dp[0] = 0;
        for (int i = 1; i <= m; i++) {
            dp[i] = -1;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = m, p = j - food[i].c; p >= 0; j--, p--) {
                if (dp[p] != -1) {
                    dp[j] = max(dp[j], dp[p] + food[i].a - (long long)j * food[i].b);
                }
            }
        }
        long long ans = 0;
        for (int i = 1; i <= m; i++) {
            ans = max(ans, dp[i]);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的 FastReader 只做一件事：快速读整数，
    // 这里用关闭同步的 cin 达到同样的效果，输入顺序：m、n，再 a[]、b[]、c[]
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> Code06_CookingPlan::m)) {
        return 0;
    }
    cin >> Code06_CookingPlan::n;
    for (int i = 1; i <= Code06_CookingPlan::n; i++) {
        Code06_CookingPlan::food[i] = Code06_CookingPlan::Food(0, 0, 0);
    }
    for (int i = 1; i <= Code06_CookingPlan::n; i++) {
        cin >> Code06_CookingPlan::food[i].a;
    }
    for (int i = 1; i <= Code06_CookingPlan::n; i++) {
        cin >> Code06_CookingPlan::food[i].b;
    }
    for (int i = 1; i <= Code06_CookingPlan::n; i++) {
        cin >> Code06_CookingPlan::food[i].c;
    }
    long long ans = Code06_CookingPlan::compute();
    cout << ans << "\n";
    return 0;
}
#endif