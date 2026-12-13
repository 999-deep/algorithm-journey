// ============================================================
// 第 127 集【扩展】动态规划优化专题1-优化尝试和状态设计-上  ·  Code03_MultiplyPositiveNegative1
// 题目：相乘为正或负的子数组数量（正式方法 + 暴力对数器）
//   数组值都不为 0，返回"乘积为正的子数组个数"和"乘积为负的子数组个数"。
//   关键：只看符号，正→0、负→1，乘法就变成异或，前缀异或即可 O(n)。
// 题目链接：（大厂笔试原题，本文件为对数器版，在线测试见 Code03_MultiplyPositiveNegative2）
// 原文件  ：src/class127/Code03_MultiplyPositiveNegative1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MultiplyPositiveNegative1.cpp -o Code03_1
// 本文件自带对数器 main，直接跑即可自测
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 相乘为正或负的子数组数量
// 给定一个长度为n的数组arr，其中所有值都不是0
// 返回有多少个子数组相乘的结果是正
// 返回有多少个子数组相乘的结果是负
// 1 <= n <= 10^6
// -10^9 <= arr[i] <= +10^9，arr[i]一定不是0
// 来自真实大厂笔试，对数器验证

// 保留原 Java 类名
struct Code03_MultiplyPositiveNegative1 {

    // 正式方法
    // 【移植说明】原版返回 int[]{ans1, ans2}。n = 10^6 时子数组总数约 5*10^11，
    // 已经超出 int，原版会溢出；这里把两个答案改成 long long（方法名 num 与变量名不变）。
    static vector<long long> num(const vector<int>& arr) {
        // 0 : 正状态
        // 1 : 负状态
        // ^ : 乘法运算
        long long cnt[2];
        cnt[0] = 1;
        cnt[1] = 0;
        long long ans1 = 0;
        long long ans2 = 0;
        for (int i = 0, cur = 0; i < (int) arr.size(); i++) {
            cur ^= arr[i] > 0 ? 0 : 1;
            ans1 += cnt[cur];
            ans2 += cnt[cur ^ 1];
            cnt[cur]++;
        }
        return vector<long long>{ans1, ans2};
    }

    // 暴力方法
    // 为了验证
    static vector<long long> right(const vector<int>& arr) {
        int n = arr.size();
        long long ans1 = 0;
        long long ans2 = 0;
        for (int i = 0; i < n; i++) {
            long long cur = 1;
            for (int j = i; j < n; j++) {
                // 原版用 long 累乘，只在小数据下验证（避免溢出）
                cur = cur * arr[j];
                if (cur > 0) {
                    ans1++;
                } else {
                    ans2++;
                }
            }
        }
        return vector<long long>{ans1, ans2};
    }

    // 为了验证
    static vector<int> randomArray(int n, int v) {
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            do {
                // 原版 (int)(Math.random() * v * 2) - v，取值范围 [-v, v-1]
                ans[i] = (int) (rand() % (v * 2)) - v;
            } while (ans[i] == 0);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    srand(666);
    // 正式方法无所谓，怎么都正确
    // 但是对数器方法是暴力乘起来，所以n和v不要太大，防止溢出
    int n = 20;
    int v = 10;
    int testTime = 10000;
    printf("测试开始\n");
    for (int i = 0; i < testTime; i++) {
        int size = rand() % n;
        vector<int> arr = Code03_MultiplyPositiveNegative1::randomArray(size, v);
        vector<long long> ans1 = Code03_MultiplyPositiveNegative1::num(arr);
        vector<long long> ans2 = Code03_MultiplyPositiveNegative1::right(arr);
        if (ans1[0] != ans2[0] || ans1[1] != ans2[1]) {
            printf("出错了!\n");
        }
    }
    printf("测试结束\n");
    return 0;
}
#endif