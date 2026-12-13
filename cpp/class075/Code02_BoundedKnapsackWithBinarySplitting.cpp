// ============================================================
// 第 075 集【必备】背包dp-多重背包、混合背包  ·  Code02_BoundedKnapsackWithBinarySplitting
// 题目：宝物筛选（多重背包，二进制分组转 01 背包）
//   一共有 n 种货物，背包容量为 t，每种货物的价值 v[i]、重量 w[i]、数量 c[i] 都给出，
//   返回选择货物不超过背包容量的情况下，能得到的最大价值。
// 题目链接：https://www.luogu.com.cn/problem/P1776
// 原文件  ：src/class075/Code02_BoundedKnapsackWithBinarySplitting.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_BoundedKnapsackWithBinarySplitting.cpp -o Code02
// 说明    ：ACM 模式，提交洛谷时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 多重背包通过二进制分组转化成01背包(模版)
// 宝物筛选
// 一共有n种货物, 背包容量为t
// 每种货物的价值(v[i])、重量(w[i])、数量(c[i])都给出
// 请返回选择货物不超过背包容量的情况下，能得到的最大的价值
// 测试链接 : https://www.luogu.com.cn/problem/P1776
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code02_BoundedKnapsackWithBinarySplitting {

    static const int MAXN = 2001;
    static const int MAXW = 40001;

    // 把每一种货物根据个数做二进制分组，去生成衍生商品
    // 衍生出来的每一种商品，价值放入v、重量放入w
    inline static int v[MAXN];
    inline static int w[MAXN];
    inline static int dp[MAXW];

    inline static int n, t, m;

    // 时间复杂度O(t * (log(第1种商品的个数) + log(第2种商品的个数) + ... + log(第n种商品的个数)))
    // 对每一种商品的个数取log，所以时间复杂度虽然大于O(n * t)，但也不会大多少
    // 多重背包最常用的方式
    // 备注：原 Java 的 MAXN 是 1001；P1776 中 n <= 100、个数可达 1e5，
    //       分组数最坏约 100 * 17 = 1700，1001 会越界，这里放大到 2001。
    static void run(istream& in, ostream& out) {
        while (in >> n) {
            in >> t;
            m = 0;
            for (int i = 1, value, weight, cnt; i <= n; i++) {
                in >> value >> weight >> cnt;
                // 整个文件最重要的逻辑 : 二进制分组
                // 一般都使用这种技巧，这段代码非常重要
                // 虽然时间复杂度不如单调队列优化的版本
                // 但是好写，而且即便是比赛，时间复杂度也达标
                // 二进制分组的时间复杂度为O(log cnt)
                for (int k = 1; k <= cnt; k <<= 1) {
                    v[++m] = k * value;
                    w[m] = k * weight;
                    cnt -= k;
                }
                if (cnt > 0) {
                    v[++m] = cnt * value;
                    w[m] = cnt * weight;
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
    Code02_BoundedKnapsackWithBinarySplitting::run(cin, cout);
    return 0;
}
#endif
