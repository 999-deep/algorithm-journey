// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code03_Astronauts1
// 题目：宇航员 · 洛谷 UVA1391 / vjudge UVA-1391
//   n 个人、三个任务 A/B/C，所有人都能干 C；年龄 >= 平均年龄的人能干 A，否则能干 B。
//   m 条厌恶关系 (x, y)，两人不能同任务；每人必须选一个任务，任务可以没人。
//   有解就按人输出 A/B/C（每人一行），无解输出 "No solution."。多组数据，n=m=0 结束。
// 题目链接：https://www.luogu.com.cn/problem/UVA1391
// 原文件  ：src/class196/Code03_Astronauts1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Astronauts1.cpp -o Code03_Astronauts1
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

struct Code03_Astronauts1 {

    static const int MAXN = 200001;
    static const int MAXM = 500001;

    static inline int n, m;
    static inline int age[MAXN];
    static inline int sumAge;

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

    static void prepare() {
        sumAge = cntg = cntd = sccCnt = 0;
        for (int i = 1; i <= (n << 1); i++) {
            head[i] = dfn[i] = low[i] = belong[i] = 0;
        }
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static bool older(int x) {
        return age[x] * n >= sumAge;
    }

    // 递归版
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
        while (n != 0 && m != 0) {
            prepare();
            for (int i = 1; i <= n; i++) {
                age[i] = in.nextInt();
                sumAge += age[i];
            }
            // 节点 i 表示「i 去 C」，节点 i + n 表示「i 去 A/B」
            for (int i = 1, x, y; i <= m; i++) {
                x = in.nextInt();
                y = in.nextInt();
                addEdge(x + n, y);
                addEdge(y + n, x);
                if (older(x) == older(y)) {
                    addEdge(x, y + n);
                    addEdge(y, x + n);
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
                for (int i = 1; i <= n; i++) {
                    if (belong[i] < belong[i + n]) {
                        if (older(i)) {
                            cout << "A\n";
                        } else {
                            cout << "B\n";
                        }
                    } else {
                        cout << "C\n";
                    }
                }
            } else {
                cout << "No solution.\n";
            }
            n = in.nextInt();
            m = in.nextInt();
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code03_Astronauts1::solve();
    return 0;
}
#endif