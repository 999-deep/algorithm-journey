// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code01_2SAT1
// 题目：2-SAT 模版题 · 洛谷 P4782 【模板】2-SAT 问题
//   n 个变量，取值 0/1；m 条限制 "x1 v1 x2 v2"，表示 (x1 = v1) 或 (x2 = v2)。
//   求一组可行解：先打印 POSSIBLE 再打印 n 个变量的值；无解打印 IMPOSSIBLE。
// 题目链接：https://www.luogu.com.cn/problem/P4782
// 原文件  ：src/class196/Code01_2SAT1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_2SAT1.cpp -o Code01_2SAT1
// 说明    ：ACM 模式，提交时把结构体名改成 Main（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 等价于原 java 的 FastReader：一次性块读，按字节扫整数
struct FastReader {
    static const int BUFSZ = 1 << 16;
    char buffer[BUFSZ];
    int ptr = 0, len = 0;

    int readByte() {
        if (ptr >= len) {
            len = (int)fread(buffer, 1, BUFSZ, stdin);
            ptr = 0;
            if (len <= 0) {
                return -1;
            }
        }
        return (unsigned char)buffer[ptr++];
    }

    int nextInt() {
        int c;
        do {
            c = readByte();
        } while (c <= ' ' && c != -1);
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readByte();
        }
        int val = 0;
        while (c > ' ' && c != -1) {
            val = val * 10 + (c - '0');
            c = readByte();
        }
        return neg ? -val : val;
    }
};

// 保留原 Java 类名（这里写成 struct），静态成员用 inline static，
// 大数组全在全局静态区，不占栈
struct Code01_2SAT1 {

    static const int MAXN = 2000001;

    static inline int n, m;

    static inline int head[MAXN];
    static inline int nxt[MAXN];
    static inline int to[MAXN];
    static inline int cntg;

    static inline int dfn[MAXN];
    static inline int low[MAXN];
    static inline int cntd;

    static inline int sta[MAXN];
    static inline int top;

    static inline int belong[MAXN];
    static inline int sccCnt;

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    static inline int stack[MAXN][3];
    static inline int u, status, e;
    static inline int stacksize;

    static void push(int u, int status, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = status;
        stack[stacksize][2] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        status = stack[stacksize][1];
        e = stack[stacksize][2];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版
    // 注意：本题 n、m 到 10^6，2n 个点最深也是 2*10^6 层，
    // 递归版在链状图上会爆栈，实际提交要用下面的迭代版（原 java 也是注释掉这份）
    static void tarjan1(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[u] = min(low[u], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
            } while (pop != u);
        }
    }

    // 迭代版
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                }
                if (status == 1 && belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            } else {
                if (dfn[u] == low[u]) {
                    sccCnt++;
                    int pop;
                    do {
                        pop = sta[top--];
                        belong[pop] = sccCnt;
                    } while (pop != u);
                }
            }
        }
    }

    static void solve() {
        FastReader in;
        n = in.nextInt();
        m = in.nextInt();
        // 节点 i 代表「x_i = 1」，节点 i + n 代表「x_i = 0」
        for (int i = 1, x1, v1, x2, v2; i <= m; i++) {
            x1 = in.nextInt();
            v1 = in.nextInt();
            x2 = in.nextInt();
            v2 = in.nextInt();
            if (v1 == 1 && v2 == 1) {
                addEdge(x1 + n, x2);
                addEdge(x2 + n, x1);
            } else if (v1 == 0 && v2 == 1) {
                addEdge(x1, x2);
                addEdge(x2 + n, x1 + n);
            } else if (v1 == 1 && v2 == 0) {
                addEdge(x2, x1);
                addEdge(x1 + n, x2 + n);
            } else {
                addEdge(x1, x2 + n);
                addEdge(x2, x1 + n);
            }
        }
        for (int i = 1; i <= (n << 1); i++) {
            if (dfn[i] == 0) {
                tarjan2(i);
            }
        }
        bool check = true;
        for (int i = 1; i <= n; i++) {
            if (belong[i] == belong[i + n]) {
                check = false;
                break;
            }
        }
        if (check) {
            cout << "POSSIBLE\n";
            // belong 小的强连通分量拓扑序更靠后，取它代表的假设
            for (int i = 1; i <= n; i++) {
                if (belong[i] < belong[i + n]) {
                    cout << "1 ";
                } else {
                    cout << "0 ";
                }
            }
        } else {
            cout << "IMPOSSIBLE\n";
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code01_2SAT1::solve();
    return 0;
}
#endif