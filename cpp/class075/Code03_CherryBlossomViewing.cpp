// ============================================================
// 第 075 集【必备】背包dp-多重背包、混合背包  ·  Code03_CherryBlossomViewing
// 题目：观赏樱花
//   给一个时间区间（背包容量 = 分钟数），n 种货物各有花费 cost、价值 val、数量 cnt；
//   cnt == 0 表示可以无限选，cnt > 0 表示最多选 cnt 个，求不超容量时的最大价值。
// 题目链接：https://www.luogu.com.cn/problem/P1833
// 原文件  ：src/class075/Code03_CherryBlossomViewing.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CherryBlossomViewing.cpp -o Code03
// 说明    ：ACM 模式，提交洛谷时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 观赏樱花
// 给定一个背包的容量t，一共有n种货物，并且给定每种货物的信息
// 花费(cost)、价值(val)、数量(cnt)
// 如果cnt == 0，代表这种货物可以无限选择
// 如果cnt > 0，那么cnt代表这种货物的数量
// 挑选货物的总容量在不超过t的情况下，返回能得到的最大价值
// 背包容量不超过1000，每一种货物的花费都>0
// 测试链接 : https://www.luogu.com.cn/problem/P1833
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 完全背包转化为多重背包
// 再把多重背包通过二进制分组转化为01背包

// 保留原 Java 类名
struct Code03_CherryBlossomViewing {

    static const int MAXN = 100001;
    static const int MAXW = 1001;
    static const int ENOUGH = 1001;

    inline static int v[MAXN];
    inline static int w[MAXN];
    inline static int dp[MAXW];

    inline static int hour1, minute1, hour2, minute2;

    inline static int t, n, m;

    // 原 Java main 的输入输出逻辑（抽成 run 便于 tests.cpp 直接喂字符串输入）
    // 输入格式："07:30 08:00" 换行 "3" 换行 "花费 价值 数量" ...
    static void run(istream& in, ostream& out) {
        while (in >> hour1) {
            // 跳过冒号
            char colon;
            in >> colon >> minute1;
            in >> hour2 >> colon >> minute2;
            if (minute1 > minute2) {
                hour2--;
                minute2 += 60;
            }
            // 计算背包容量
            t = (hour2 - hour1) * 60 + minute2 - minute1;
            in >> n;
            m = 0;
            for (int i = 0, cost, val, cnt; i < n; i++) {
                in >> cost >> val >> cnt;
                if (cnt == 0) {
                    cnt = ENOUGH;
                }
                // 二进制分组
                for (int k = 1; k <= cnt; k <<= 1) {
                    v[++m] = k * val;
                    w[m] = k * cost;
                    cnt -= k;
                }
                if (cnt > 0) {
                    v[++m] = cnt * val;
                    w[m] = cnt * cost;
                }
            }
            out << compute() << '\n';
        }
    }

    // 01背包的空间压缩代码(模版)
    static int compute() {
        fill(dp, dp + t + 1, 0);
        for (int i = 1; i <= m; i++) {
            for (int j = t; j >= w[i]; j--) {
                dp[j] = max(dp[j], dp[j - w[i]] + v[i]);
            }
        }
        return dp[t];
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code03_CherryBlossomViewing::run(cin, cout);
    return 0;
}
#endif