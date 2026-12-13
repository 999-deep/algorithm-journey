// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code04_Constraints1
// 题目：约束条件 · Codeforces 1697F / 洛谷 CF1697F
//   构造长度为 n 的非递减数组 arr，每个元素在 [1, k]。m 条约束：
//     1 i x   ：arr[i] != x
//     2 i j x ：arr[i] + arr[j] <= x
//     3 i j x ：arr[i] + arr[j] >= x
//   无解输出 -1，有解输出任意一组 arr。
// 题目链接：https://codeforces.com/problemset/problem/1697/F
// 原文件  ：src/class196/Code04_Constraints1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Constraints1.cpp -o Code04_Constraints1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           节点 cntt 最多 n*(k+1)*2 ≈ 2*10^4*11*2 = 4.4*10^5，递归 tarjan
//           在这种规模上有一定爆栈风险；原 java 只写了递归版，这里照留。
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

struct Code04_Constraints1 {

    static const int MAXN = 20001;
    static const int MAXM = 2000001;
    static const int MAXK = 12;
    static const int MAXT = MAXN * MAXK * 2;

    static inline int t, n, m, k;

    // id[i][v][0] : arr[i] <  v
    // id[i][v][1] : arr[i] >= v
    static inline int id[MAXN][MAXK][2];
    static inline int cntt;

    static inline int head[MAXT];
    static inline int nxt[MAXM];
    static inline int to[MAXM];
    static inline int cntg;

    static inline int dfn[MAXT];
    static inline int low[MAXT];
    static inline int cntd;

    static inline int sta[MAXT];
    static inline int top;

    static inline int belong[MAXT];
    static inline int sccCnt;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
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

    static void prepare() {
        cntg = cntd = sccCnt = 0;
        for (int i = 1; i <= cntt; i++) {
            head[i] = dfn[i] = low[i] = belong[i] = 0;
        }
        // 每个假设分配节点编号
        cntt = 0;
        for (int i = 1; i <= n; i++) {
            for (int v = 1; v <= k + 1; v++) {
                id[i][v][0] = ++cntt;
                id[i][v][1] = ++cntt;
            }
        }
        // 天然成立
        for (int i = 1; i <= n; i++) {
            for (int v = 1; v <= k; v++) {
                addEdge(id[i][v][0], id[i][v + 1][0]);
                addEdge(id[i][v + 1][1], id[i][v][1]);
            }
        }
        // 数组非递减
        for (int i = 1; i < n; i++) {
            for (int v = 1; v <= k; v++) {
                addEdge(id[i + 1][v][0], id[i][v][0]);
                addEdge(id[i][v][1], id[i + 1][v][1]);
            }
        }
        // 每个位置的值在[1, k]范围
        // 规避错误假设
        // 强连通分量解决2-SAT问题的特性，永远选择拓扑序靠后的假设
        // (值 < 1) -> (值 >= 1)，推出矛盾固然不可行，如果无矛盾，会以后者为准
        // (值 >= k+1) -> (值 < k+1)，推出矛盾固然不可行，如果无矛盾，会以后者为准
        for (int i = 1; i <= n; i++) {
            addEdge(id[i][1][0], id[i][1][1]);
            addEdge(id[i][k + 1][1], id[i][k + 1][0]);
        }
    }

    static void notEqual(int i, int x) {
        addEdge(id[i][x][1], id[i][x + 1][1]);
        addEdge(id[i][x + 1][0], id[i][x][0]);
    }

    static void lessEqual(int i, int j, int x) {
        for (int w = 1; w <= k; w++) {
            if (w >= x) {
                notEqual(i, w);
            } else {
                if (x - w + 1 <= k) {
                    addEdge(id[i][w][1], id[j][x - w + 1][0]);
                    addEdge(id[j][x - w + 1][1], id[i][w][0]);
                }
            }
        }
    }

    static void moreEqual(int i, int j, int x) {
        for (int w = 1; w <= k; w++) {
            if (w <= x - k - 1) {
                notEqual(i, w);
            } else {
                if (x - w > 1) {
                    addEdge(id[i][w + 1][0], id[j][x - w][1]);
                    addEdge(id[j][x - w][0], id[i][w + 1][1]);
                }
            }
        }
    }

    static void solve() {
        FastReader in;
        t = in.nextInt();
        for (int c = 1; c <= t; c++) {
            n = in.nextInt();
            m = in.nextInt();
            k = in.nextInt();
            prepare();
            for (int i = 1, op, x, y, v; i <= m; i++) {
                op = in.nextInt();
                if (op == 1) {
                    x = in.nextInt();
                    v = in.nextInt();
                    notEqual(x, v);
                } else if (op == 2) {
                    x = in.nextInt();
                    y = in.nextInt();
                    v = in.nextInt();
                    lessEqual(x, y, v);
                    int tmp = x;
                    x = y;
                    y = tmp;
                    lessEqual(x, y, v);
                } else {
                    x = in.nextInt();
                    y = in.nextInt();
                    v = in.nextInt();
                    moreEqual(x, y, v);
                    int tmp = x;
                    x = y;
                    y = tmp;
                    moreEqual(x, y, v);
                }
            }
            for (int i = 1; i <= cntt; i++) {
                if (dfn[i] == 0) {
                    tarjan(i);
                }
            }
            bool check = true;
            for (int i = 1; i <= n; i++) {
                for (int v = 1; v <= k + 1; v++) {
                    if (belong[id[i][v][0]] == belong[id[i][v][1]]) {
                        check = false;
                        break;
                    }
                }
                if (!check) {
                    break;
                }
            }
            if (check) {
                for (int i = 1; i <= n; i++) {
                    for (int v = k; v >= 1; v--) {
                        if (belong[id[i][v][1]] < belong[id[i][v][0]]) {
                            cout << v << " ";
                            break;
                        }
                    }
                }
                cout << "\n";
            } else {
                cout << -1 << "\n";
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code04_Constraints1::solve();
    return 0;
}
#endif