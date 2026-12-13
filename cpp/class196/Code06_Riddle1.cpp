// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code06_Riddle1
// 题目：谜语 · 洛谷 P6378 [PA2010] Riddle
//   无向图 n 点 m 边，k 个阵营，每个点恰好属于一个阵营；
//   选一些点为关键点：每个阵营至少一个关键点，且每条边至少一个端点关键。
//   有方案输出 TAK，否则 NIE。
// 题目链接：https://www.luogu.com.cn/problem/P6378
// 原文件  ：src/class196/Code06_Riddle1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Riddle1.cpp -o Code06_Riddle1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           规模到 10^6，点数是 2n 量级，"阵营里至少选一个" 用前后缀优化建图压成 O(n) 条边。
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

struct Code06_Riddle1 {

    static const int MAXN = 5000001;
    static const int MAXM = 10000001;

    static inline int n, m, k, w, cntt;
    static inline int arr[MAXN];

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

    // 前后缀优化建图
    static void link() {
        cntt++;
        addEdge(cntt, arr[1] + n);
        for (int i = 2; i <= w; i++) {
            cntt++;
            addEdge(cntt, arr[i] + n);
            addEdge(arr[i], cntt - 1);
            addEdge(cntt, cntt - 1);
        }
        cntt++;
        addEdge(cntt, arr[w] + n);
        for (int i = w - 1; i >= 1; i--) {
            cntt++;
            addEdge(cntt, arr[i] + n);
            addEdge(arr[i], cntt - 1);
            addEdge(cntt, cntt - 1);
        }
    }

    // 递归版（本题 5*10^6 个点，递归必爆栈，只作为对照保留）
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
        k = in.nextInt();
        cntt = n << 1;
        // 节点 i：i 是关键点；节点 i + n：i 不是关键点
        // 一条边 (u, v) 至少一端关键 <=> u 非关键 -> v 关键
        for (int i = 1, u, v; i <= m; i++) {
            u = in.nextInt();
            v = in.nextInt();
            addEdge(u + n, v);
            addEdge(v + n, u);
        }
        for (int i = 1; i <= k; i++) {
            w = in.nextInt();
            for (int j = 1; j <= w; j++) {
                arr[j] = in.nextInt();
            }
            link();
        }
        for (int i = 1; i <= cntt; i++) {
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
        cout << (check ? "TAK" : "NIE") << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code06_Riddle1::solve();
    return 0;
}
#endif