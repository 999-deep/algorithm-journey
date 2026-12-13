// ============================================================
// 第 196 集【挺难】2-SAT 问题  ·  Code01_2SAT2
// 题目：2-SAT 模版题 · 洛谷 P4782 【模板】2-SAT 问题
//   同一道题的 C++ 版（原 java 文件里就是注释着的 C++ 代码，这里整理成合法 cpp）。
//   n 个变量、m 条限制，求一组可行解；无解输出 IMPOSSIBLE。
// 题目链接：https://www.luogu.com.cn/problem/P4782
// 原文件  ：src/class196/Code01_2SAT2.java（内容为注释掉的 C++）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_2SAT2.cpp -o Code01_2SAT2
// 说明    ：ACM 模式，提交时把下面的全局变量平移进 Main 即可。
//           这一版用递归 tarjan，2n 个点最深 2*10^6 层，链状图上会爆栈，
//           所以作者才在 Code01_2SAT1 里另写了迭代版；两份代码逻辑一致。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 2000001;
int n, m;

int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int belong[MAXN];
int sccCnt;

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

void tarjan(int u) {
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

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, x1, v1, x2, v2; i <= m; i++) {
        cin >> x1 >> v1 >> x2 >> v2;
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
            tarjan(i);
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
        cout << "POSSIBLE" << "\n";
        for (int i = 1; i <= n; i++) {
            if (belong[i] < belong[i + n]) {
                cout << "1 ";
            } else {
                cout << "0 ";
            }
        }
    } else {
        cout << "IMPOSSIBLE" << "\n";
    }
    return 0;
}
#endif