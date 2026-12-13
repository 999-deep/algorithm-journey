// ============================================================
// 第 051 集【必备】二分答案法与相关题目  ·  Code01_KokoEatingBananas
// 题目：爱吃香蕉的珂珂
//   有 n 堆香蕉，每小时选一堆吃掉 k 根（不足 k 根就吃完这堆），
//   返回 h 小时内吃完所有香蕉的最小速度 k。
// 题目链接：https://leetcode.cn/problems/koko-eating-bananas/
// 原文件  ：src/class051/Code01_KokoEatingBananas.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_KokoEatingBananas.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_KokoEatingBananas {

    // 时间复杂度O(n * log(max))，额外空间复杂度O(1)
    static int minEatingSpeed(const vector<int>& piles, int h) {
        // 最小且达标的速度，范围[l,r]
        int l = 1;
        int r = 0;
        for (int pile : piles) {
            r = max(r, pile);
        }
        // [l,r]不停二分
        int ans = 0;
        int m = 0;
        while (l <= r) {
            // m = (l + r) / 2
            m = l + ((r - l) >> 1);
            if (f(piles, m) <= h) {
                // 达标！
                // 记录答案，去左侧二分
                ans = m;
                // l....m....r
                // l..m-1
                r = m - 1;
            } else {
                // 不达标
                l = m + 1;
            }
        }
        return ans;
    }

    // 香蕉重量都在piles
    // 速度就定成speed
    // 返回吃完所有的香蕉，耗费的小时数量
    // 原 Java 用 long 累加，这里对应 long long（Windows 下 long 是 32 位）
    static long long f(const vector<int>& piles, int speed) {
        long long ans = 0;
        for (int pile : piles) {
            // (a/b)结果向上取整，如果a和b都是非负数，可以写成(a+b-1)/b
            // "讲解032-位图"讲了这种写法，不会的同学可以去看看
            // 这里不再赘述
            ans += (pile + speed - 1) / speed;
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n, h;
    while (cin >> n >> h) {
        vector<int> piles(n);
        for (int i = 0; i < n; i++) {
            cin >> piles[i];
        }
        cout << Code01_KokoEatingBananas::minEatingSpeed(piles, h) << '\n';
    }
    return 0;
}
#endif