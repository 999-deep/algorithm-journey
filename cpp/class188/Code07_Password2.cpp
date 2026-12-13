// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code07_Password2
// 题目：所有可能的密码串 · POJ 1780 Code
//   本文件对应原 java 里「C++ 版」的那份代码，逻辑与 Code07_Password1
//   完全一样，区别是按原 C++ 版用 cstdio 的 scanf/putchar 做读写。
//   多组数据，读到 0 结束。
//   1 <= n <= 6
// 题目链接：http://poj.org/problem?id=1780
// 原文件  ：src/class188/Code07_Password2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Password2.cpp -o Code07_2
// 说明    ：ACM 模式；本题递归深度极大，只有迭代版能过。
// ============================================================
#include <cstdio>

const int MAXN = 1000002;
int n, k, m;

int cur[MAXN];
int path[MAXN];
int cntp;

int sta[MAXN][2];
int u, e;
int stacksize;

void push(int u, int e) {
    sta[stacksize][0] = u;
    sta[stacksize][1] = e;
    stacksize++;
}

void pop() {
    stacksize--;
    u = sta[stacksize][0];
    e = sta[stacksize][1];
}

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

void euler(int node, int edge) {
    stacksize = 0;
    push(node, edge);
    while (stacksize > 0) {
        pop();
        if (cur[u] < k) {
            int ne = cur[u]++;
            push(u, e);
            push((u * k + ne) % m, ne);
        } else {
            path[++cntp] = e;
        }
    }
}

#ifndef NO_MAIN
int main() {
    int len;
    int num = 10;
    scanf("%d", &len);
    while (len != 0) {
        prepare(len, num);
        euler(0, -1);
        for (int i = 1; i <= n - 1; i++) {
            putchar('0');
        }
        for (int i = cntp - 1; i >= 1; i--) {
            putchar((char)('0' + path[i]));
        }
        putchar('\n');
        scanf("%d", &len);
    }
    return 0;
}
#endif