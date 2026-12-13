// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code09_KillingGame2
// 题目：杀人游戏 · 洛谷 P4819 [中山市选2011] 杀人游戏
//   最优盘问策略下杀手不爆炸还被揪出来的概率，保留 6 位小数。
// 题目链接：https://www.luogu.com.cn/problem/P4819
// 原文件  ：src/class190/Code09_KillingGame2.java
// 说明    ：原 java 文件正文是整段注释的 C++ 代码（左老师 C++ 版），
//          这里还原成可编译文件。原版读入用 scanf。
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_KillingGame2.cpp -o Code09b
// 注意    ：递归 tarjan，n 到 10^5。实测 10^5 长链在 Windows 默认 1MB 栈上
//          直接 STATUS_STACK_OVERFLOW（0xC00000FD），加 '-Wl,--stack,67108864'
//          后输出正确；Logic 本身没问题，是栈的事。懒得加大栈就用 Code09_KillingGame1。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
const int MAXM = 300001;
int n, m;
int a[MAXM];
int b[MAXM];

int head[MAXN];
int nxt[MAXM];
int to[MAXM];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int belong[MAXN];
int sccSiz[MAXN];
int sccCnt;

long long edgeArr[MAXM];
int cnte;

int indegree[MAXN];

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
        sccSiz[sccCnt] = 0;
        int popv;
        do {
            popv = sta[top--];
            belong[popv] = sccCnt;
            sccSiz[sccCnt]++;
        } while (popv != u);
    }
}

void condense() {
    cntg = 0;
    for (int i = 1; i <= sccCnt; i++) {
        head[i] = 0;
    }
    cnte = 0;
    for (int i = 1; i <= m; i++) {
        int scc1 = belong[a[i]];
        int scc2 = belong[b[i]];
        if (scc1 != scc2) {
            edgeArr[++cnte] = ((1LL * scc1) << 32) | (unsigned int) scc2;
        }
    }
    sort(edgeArr + 1, edgeArr + cnte + 1);
    long long pre = 0, cur;
    for (int i = 1; i <= cnte; i++) {
        cur = edgeArr[i];
        if (cur != pre) {
            int scc1 = (int)(cur >> 32);
            int scc2 = (int)(cur & 0xffffffffLL);
            indegree[scc2]++;
            addEdge(scc1, scc2);
            pre = cur;
        }
    }
}

bool isolated(int i) {
    if (indegree[i] > 0 || sccSiz[i] > 1) {
        return false;
    }
    if (head[i] == 0) {
        return true;
    }
    for (int e = head[i]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (indegree[v] == 1) {
            return false;
        }
    }
    return true;
}

double compute() {
    int inZero = 0;
    for (int i = 1; i <= sccCnt; i++) {
        if (indegree[i] == 0) {
            inZero++;
        }
    }
    for (int i = 1; i <= sccCnt; i++) {
        if (isolated(i)) {
            inZero--;
            break;
        }
    }
    return 1.0 - (double) inZero / (double) n;
}

#ifndef NO_MAIN
int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++) {
        scanf("%d%d", &a[i], &b[i]);
        addEdge(a[i], b[i]);
    }
    for (int i = 1; i <= n; i++) {
        if (dfn[i] == 0) {
            tarjan(i);
        }
    }
    condense();
    double ans = compute();
    printf("%.6f\n", ans);
    return 0;
}
#endif