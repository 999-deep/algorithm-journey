// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code02_Committee1
// 题目：和平委员会 · 洛谷 P5782 [POI2001] 和平委员会
//   n 个团体，第 i 个团体的两名代表编号 2i-1 和 2i；
//   m 条讨厌关系 (x, y) 表示这两人不能同时入选。
//   每个团体恰好选 1 人，且选出的 n 人两两不讨厌。
//   无解打印 NIE，否则按编号升序打印 n 个入选代表。
// 题目链接：https://www.luogu.com.cn/problem/P5782
// 原文件  ：src/class196/Code02_Committee1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Committee1.cpp -o Code02_Committee1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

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

struct Code02_Committee1 {

    static const int MAXN = 20001;
    static const int MAXM = 50001;

    static inline int n, m;

    static inline int head[MAXN];
    static inline int nxt[MAXM];
    static inline int to[MAXM];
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

    // 递归版（n 到 8000，2n = 16000 层，够用但不保险）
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

    // 同一团体的另一个代表
    static int other(int x) {
        return (x & 1) == 0 ? (x - 1) : (x + 1);
    }

    static void solve() {
        FastReader in;
        n = in.nextInt();
        m = in.nextInt();
        // 讨厌 (u, v)：选了 u 就只能选 v 的同团体另一人
        for (int i = 1, u, v; i <= m; i++) {
            u = in.nextInt();
            v = in.nextInt();
            addEdge(u, other(v));
            addEdge(v, other(u));
        }
        for (int i = 1; i <= (n << 1); i++) {
            if (dfn[i] == 0) {
                tarjan2(i);
            }
        }
        bool check = true;
        for (int i = 1, a, b; i <= n; i++) {
            a = i << 1;
            b = a - 1;
            if (belong[a] == belong[b]) {
                check = false;
            }
        }
        if (check) {
            for (int i = 1, a, b; i <= n; i++) {
                a = i << 1;
                b = a - 1;
                if (belong[a] < belong[b]) {
                    cout << a << "\n";
                } else {
                    cout << b << "\n";
                }
            }
        } else {
            cout << "NIE\n";
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code02_Committee1::solve();
    return 0;
}
#endif