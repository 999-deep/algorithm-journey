// ============================================================
// 第 127 集【扩展】动态规划优化专题1-优化尝试和状态设计-上  ·  Code06_FrogCrossRiver
// 题目：过河踩过的最少石子数（洛谷 P1052）
//   0~n 的数轴，石子 m 个，每次跳 [s,t] 内任意正整数，跳到或跳过 n 就算过河，
//   求最少踩到的石子数。n 到 10^7，但 s、t <= 10、m <= 100 —— 离散化压缩距离。
// 题目链接：https://www.luogu.com.cn/problem/P1052
// 原文件  ：src/class127/Code06_FrogCrossRiver.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_FrogCrossRiver.cpp -o Code06
// 提交时把类名改成 Main（本题为 ACM 模式）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 过河踩过的最少石子数
// 在河上有一座独木桥，一只青蛙想沿着独木桥从河的一侧跳到另一侧
// 在桥上有一些石子，青蛙很讨厌踩在这些石子上
// 我们可以把独木桥上青蛙可能到达的点看成数轴上的一串整点0...n
// 其中n是桥的长度，坐标为0的点表示桥的起点，坐标为n的点表示桥的终点
// 青蛙从桥的起点开始，不停的向终点方向跳跃，一次跳跃的距离是[s,t]之间的任意正整数
// 当青蛙跳到或跳过坐标为n的点时，就算青蛙已经跳出了独木桥
// 题目给出独木桥的长度n，青蛙跳跃的距离范围s、t，题目还给定m个桥上石子的位置
// 你的任务是确定青蛙要想过河，最少需要踩到的石子数
// 1 <= n <= 10^7
// 1 <= s <= t <= 10
// 1 <= m <= 100
// 测试链接 : https://www.luogu.com.cn/problem/P1052
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有用例

// 保留原 Java 类名
struct Code06_FrogCrossRiver {

    static const int MAXN = 101;

    static const int MAXL = 100001;

    inline static int arr[MAXN];

    inline static int where[MAXN];

    inline static int dp[MAXL];

    inline static bool stone[MAXL];

    inline static int n, s, t, m, safe;

    static int compute() {
        // 原版靠静态区默认值只跑一组数据；这里显式清零，保证对拍/多组调用结果正确
        fill(stone, stone + MAXL, false);
        fill(where, where + MAXN, 0);
        fill(dp, dp + MAXL, 0);
        sort(arr + 1, arr + m + 1);
        if (s == t) {
            int ans = 0;
            for (int i = 1; i <= m; i++) {
                if (arr[i] % s == 0) {
                    ans++;
                }
            }
            return ans;
        } else { // s < t
            // 可以直接给一个足够安全的距离，不需要算
            // 因为s和t不大，都<= 10
            // safe = 201;
            safe = reduce(s, t);
            for (int i = 1; i <= m; i++) {
                where[i] = where[i - 1] + min(arr[i] - arr[i - 1], safe);
                stone[where[i]] = true;
            }
            // where[m] + safe : 最后一颗石子 + 安全距离
            // 过了这个安全距离之后，dp值不会再有变化，也不会再遇到石子
            n = where[m] + safe;
            fill(dp + 1, dp + n + 1, MAXN);
            for (int i = 1; i <= n; i++) {
                for (int j = max(i - t, 0); j <= i - s; j++) {
                    dp[i] = min(dp[i], dp[j] + (stone[i] ? 1 : 0));
                }
            }
            int ans = MAXN;
            for (int i = where[m] + 1; i <= n; i++) {
                ans = min(ans, dp[i]);
            }
            return ans;
        }
    }

    static const int MAXK = 201;

    inline static bool reach[MAXK];

    // 一旦s和t定了，那么距离多远就可以缩减呢？
    // 做实验！
    static int reduce(int s, int t) {
        fill(reach, reach + MAXK, false);
        int cnt = 0;
        int ans = 0;
        for (int i = 0; i < MAXK; i++) {
            for (int j = i + s; j < min(i + t + 1, MAXK); j++) {
                reach[j] = true;
            }
            if (!reach[i]) {
                cnt = 0;
            } else {
                cnt++;
            }
            if (cnt == t) {
                ans = i;
                break;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    if (scanf("%d %d %d %d", &Code06_FrogCrossRiver::n, &Code06_FrogCrossRiver::s,
              &Code06_FrogCrossRiver::t, &Code06_FrogCrossRiver::m) != 4) return 0;
    for (int i = 1; i <= Code06_FrogCrossRiver::m; i++) {
        scanf("%d", &Code06_FrogCrossRiver::arr[i]);
    }
    printf("%d\n", Code06_FrogCrossRiver::compute());
    return 0;
}
#endif