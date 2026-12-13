// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code08_Taiko2
// 题目：太鼓达人 · 洛谷 P10950 / LOJ 10110
//   本文件对应原 java 里「C++ 版」的那份代码，逻辑与 Code08_Taiko1
//   完全一样，区别是按原 C++ 版用全局数组 + 自由函数写。
//   1 <= n <= 11
// 题目链接：https://www.luogu.com.cn/problem/P10950
// 原文件  ：src/class188/Code08_Taiko2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Taiko2.cpp -o Code08_2
// 说明    ：ACM 模式。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 3001;
int n, k, m;

int cur[MAXN];
int path[MAXN];
int cntp;

void prepare(int len, int num) {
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

void euler(int u, int e) {
    while (cur[u] < k) {
        int ne = cur[u]++;
        euler((u * k + ne) % m, ne);
    }
    path[++cntp] = e;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int len;
    cin >> len;
    int num = 2;
    prepare(len, num);
    euler(0, -1);
    cout << (m * k) << " ";
    for (int i = 1; i <= n - 1; i++) {
        cout << "0";
    }
    for (int i = cntp - 1; i >= n; i--) {
        cout << path[i];
    }
    cout << "\n";
    return 0;
}
#endif