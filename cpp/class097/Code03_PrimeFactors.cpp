// ============================================================
// 第 097 集【必备】质数判断、质因子分解、质数筛  ·  Code03_PrimeFactors
// 题目：数字 n 拆分质数因子 / 按公因数计算最大组件大小
//   前半：打印 n 的所有质因子（O(根号n)）。
//   后半：LeetCode 952，nums 中两个数有 >1 的公因子就连边，求最大连通分量大小。
// 题目链接：https://leetcode.cn/problems/largest-component-size-by-common-factor/
// 原文件  ：src/class097/Code03_PrimeFactors.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_PrimeFactors.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_PrimeFactors {

    // 打印所有n的质因子，时间复杂度O(根号n)
    static void f(int n) {
        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) {
                cout << i << "\n";
                while (n % i == 0) {
                    n /= i;
                }
            }
        }
        if (n > 1) {
            cout << n << "\n";
        }
    }

    // 按公因数计算最大组件大小
    // 给定一个由不同正整数的组成的非空数组 nums
    // 如果 nums[i] 和 nums[j] 有一个大于1的公因子，那么这两个数之间有一条无向边
    // 返回 nums中最大连通组件的大小。
    // 测试链接 : https://leetcode.cn/problems/largest-component-size-by-common-factor/
    // 提交以下代码，可以通过所有测试用例

    static const int MAXV = 100001;

    // factors[a] = b
    // a这个质数因子，最早被下标b的数字拥有
    inline static int factors[MAXV];

    // 讲解056、讲解057 - 并查集模版
    static const int MAXN = 20001;

    inline static int father[MAXN];

    inline static int size[MAXN];

    inline static int n = 0;

    static void build() {
        for (int i = 0; i < n; i++) {
            father[i] = i;
            size[i] = 1;
        }
        // Arrays.fill(factors, -1)
        std::fill(factors, factors + MAXV, -1);
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    // 原方法名是 union，union 是 C++ 关键字，只能改名为 unionSets（逻辑一字不改）
    static void unionSets(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            size[fy] += size[fx];
        }
    }

    static int maxSize() {
        int ans = 0;
        for (int i = 0; i < n; i++) {
            ans = std::max(ans, size[i]);
        }
        return ans;
    }

    // 正式方法
    // 时间复杂度O(n * 根号v)
    static int largestComponentSize(vector<int>& arr) {
        n = (int) arr.size();
        build();
        for (int i = 0, x; i < n; i++) {
            x = arr[i];
            for (int j = 2; j * j <= x; j++) {
                if (x % j == 0) {
                    if (factors[j] == -1) {
                        factors[j] = i;
                    } else {
                        unionSets(factors[j], i);
                    }
                    while (x % j == 0) {
                        x /= j;
                    }
                }
            }
            if (x > 1) {
                if (factors[x] == -1) {
                    factors[x] = i;
                } else {
                    unionSets(factors[x], i);
                }
            }
        }
        return maxSize();
    }

};

#ifndef NO_MAIN
int main() {
    // 展示分解质因子过程
    int n = 4012100;
    Code03_PrimeFactors::f(n);
    return 0;
}
#endif