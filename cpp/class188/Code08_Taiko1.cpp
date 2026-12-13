// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code08_Taiko1
// 题目：太鼓达人 · 洛谷 P10950 / LOJ 10110
//   n 位二进制串共 2^n 种。构造一个可循环使用的串，使其连续子串包含所有
//   二进制状态（循环串，末尾可以接回开头），求最小长度和字典序最小方案。
//   例：n=3 时长度 8，方案 00010111（000,001,010,101,011,111,110,100 各一次）。
//   1 <= n <= 11；代码按 k 进制推广实现（本题 k = 2）。
// 题目链接：https://www.luogu.com.cn/problem/P10950
// 原文件  ：src/class188/Code08_Taiko1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Taiko1.cpp -o Code08_1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           本质是 de Bruijn 序列，点 = n-1 位状态，边 = 追加一位，跑欧拉回路。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code08_Taiko1 {

    static constexpr int MAXN = 3001;

    inline static int n, k, m;

    inline static int cur[MAXN];
    inline static int path[MAXN];
    inline static int cntp;

    static void prepare(int len, int num) {
        n = len;
        k = num;
        m = 1;
        for (int i = 1; i <= n - 1; i++) {
            m *= k;
        }
        for (int i = 0; i < m; i++) {
            cur[i] = 0;
        }
        cntp = 0;
    }

    // 递归深度最多 m*k = 2^11，不会爆栈
    static void euler(int u, int e) {
        while (cur[u] < k) {
            int ne = cur[u]++;
            euler((u * k + ne) % m, ne);
        }
        path[++cntp] = e;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code08_Taiko1;
    int len;
    cin >> len;
    int num = 2;
    C::prepare(len, num);
    C::euler(0, -1);
    // 最短长度就是点数 * 进制 = m * k
    cout << (C::m * C::k) << " ";
    for (int i = 1; i <= C::n - 1; i++) {
        cout << "0";
    }
    for (int i = C::cntp - 1; i >= C::n; i--) {
        cout << C::path[i];
    }
    cout << "\n";
    return 0;
}
#endif