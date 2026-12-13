// ============================================================
// 第 075 集【必备】背包dp-多重背包、混合背包  ·  Code05_MixedKnapsack
// 题目：能成功找零的钱数种类（Coins / 混合背包 + 多重背包普通窗口优化）
//   每种货币面值 val[i]、拥有数量 cnt[i]；问 1..m 里有多少个钱数能被恰好凑出（找零成功）。
// 题目链接：http://poj.org/problem?id=1742
// 题目链接：https://www.luogu.com.cn/problem/P10973
// 原文件  ：src/class075/Code05_MixedKnapsack.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MixedKnapsack.cpp -o Code05
// 说明    ：ACM 模式，提交时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 混合背包 + 多重背包普通窗口优化
// 能成功找零的钱数种类
// 每一种货币都给定面值val[i]，和拥有的数量cnt[i]
// 想知道目前拥有的货币，在钱数为1、2、3...m时
// 能找零成功的钱数有多少
// 也就是说当钱数的范围是1~m
// 返回这个范围上有多少可以找零成功的钱数
// 比如只有3元的货币，数量是5张
// m = 10
// 那么在1~10范围上，只有钱数是3、6、9时，可以成功找零
// 所以返回3表示有3种钱数可以找零成功
// 测试链接 : http://poj.org/problem?id=1742
// 测试链接 : https://www.luogu.com.cn/problem/P10973
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code05_MixedKnapsack {

    static const int MAXN = 101;
    static const int MAXM = 100001;

    inline static int val[MAXN];
    inline static int cnt[MAXN];
    inline static bool dp[MAXM];

    inline static int n, m;

    // 直接提供空间压缩版
    static int compute() {
        fill(dp + 1, dp + m + 1, false);
        dp[0] = true;
        for (int i = 1; i <= n; i++) {
            if (cnt[i] == 1) {
                // 01背包的空间压缩实现是从右往左更新的
                for (int j = m; j >= val[i]; j--) {
                    if (dp[j - val[i]]) {
                        dp[j] = true;
                    }
                }
            } else if (val[i] * cnt[i] > m) {
                // 完全背包的空间压缩实现是从左往右更新的
                for (int j = val[i]; j <= m; j++) {
                    if (dp[j - val[i]]) {
                        dp[j] = true;
                    }
                }
            } else {
                // 多重背包的空间压缩实现
                // 每一组都是从右往左更新的
                // 同余分组
                for (int mod = 0; mod < val[i]; mod++) {
                    int trueCnt = 0;
                    for (int j = m - mod, size = 0; j >= 0 && size <= cnt[i]; j -= val[i], size++) {
                        trueCnt += dp[j] ? 1 : 0;
                    }
                    for (int j = m - mod, l = j - val[i] * (cnt[i] + 1); j >= 1; j -= val[i], l -= val[i]) {
                        if (dp[j]) {
                            trueCnt--;
                        } else {
                            if (trueCnt != 0) {
                                dp[j] = true;
                            }
                        }
                        if (l >= 0) {
                            trueCnt += dp[l] ? 1 : 0;
                        }
                    }
                }
            }
        }
        int ans = 0;
        for (int i = 1; i <= m; i++) {
            if (dp[i]) {
                ans++;
            }
        }
        return ans;
    }

    // 原 Java main 的输入输出逻辑（抽成 run 便于 tests.cpp 直接喂字符串输入）
    // 输入：多组 "n m"，n 个面值，n 个数量；"0 0" 结束。
    static void run(istream& in, ostream& out) {
        while (in >> n) {
            in >> m;
            if (n != 0 || m != 0) {
                for (int i = 1; i <= n; i++) {
                    in >> val[i];
                }
                for (int i = 1; i <= n; i++) {
                    in >> cnt[i];
                }
                out << compute() << '\n';
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code05_MixedKnapsack::run(cin, cout);
    return 0;
}
#endif