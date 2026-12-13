// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code09_KillingGame1
// 题目：杀人游戏 · 洛谷 P4819 [中山市选2011] 杀人游戏
//   n 个人里恰好一个杀手，概率均等。m 条单向「知晓」关系，且可传递。
//   盘问一个人能拿到他的身份和他知晓的所有情况；盘问到杀手就全员爆炸。
//   你了解整张关系网、用最优策略，求杀手不爆炸还能被揪出来的概率（保留 6 位）。
// 题目链接：https://www.luogu.com.cn/problem/P4819
// 原文件  ：src/class190/Code09_KillingGame1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_KillingGame1.cpp -o Code09
// 说明    ：缩点后只需盘问每个入度为 0 的 SCC（一个 SCC 问一个就全知道）；
//          若存在「孤立」的 SCC，它最后一个问就不用问了，概率能少除一个 n。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code09_KillingGame1 {

    static const int MAXN = 100001;
    static const int MAXM = 300001;
    inline static int n, m;

    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sccSiz[MAXN];
    inline static int sccCnt;

    // 缩点后的边：(scc1, scc2) 压成一个 long，排序去重
    inline static long long edgeArr[MAXM];
    inline static int cnte;

    inline static int indegree[MAXN];

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stackArr[MAXN][3];
    inline static int u, status, e;
    inline static int stacksize;

    static void push(int uu, int st, int ee) {
        stackArr[stacksize][0] = uu;
        stackArr[stacksize][1] = st;
        stackArr[stacksize][2] = ee;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stackArr[stacksize][0];
        status = stackArr[stacksize][1];
        e = stackArr[stacksize][2];
    }

    static void addEdge(int uu, int v) {
        nxt[++cntg] = head[uu];
        to[cntg] = v;
        head[uu] = cntg;
    }

    // 递归版，java 会爆栈，C++ 深链也要加大栈
    static void tarjan1(int uu) {
        dfn[uu] = low[uu] = ++cntd;
        sta[++top] = uu;
        for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
            int v = to[ee];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[uu] = min(low[uu], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[uu] = min(low[uu], dfn[v]);
                }
            }
        }
        if (dfn[uu] == low[uu]) {
            sccCnt++;
            sccSiz[sccCnt] = 0;
            int popv;
            do {
                popv = sta[top--];
                belong[popv] = sccCnt;
                sccSiz[sccCnt]++;
            } while (popv != uu);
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
                    sccSiz[sccCnt] = 0;
                    int popv;
                    do {
                        popv = sta[top--];
                        belong[popv] = sccCnt;
                        sccSiz[sccCnt]++;
                    } while (popv != u);
                }
            }
        }
    }

    static void condense() {
        cntg = 0;
        for (int i = 1; i <= sccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int scc1 = belong[a[i]];
            int scc2 = belong[b[i]];
            if (scc1 != scc2) {
                // java 里是 (long) scc1 << 32 | scc2，scc2 当低 32 位用，
                // 这里强转 unsigned int 保证高位不脏（>>> 与 >> 的差异）
                edgeArr[++cnte] = ((long long) scc1 << 32) | (unsigned int) scc2;
            }
        }
        sort(edgeArr + 1, edgeArr + cnte + 1);
        long long pre = 0, cur;
        for (int i = 1; i <= cnte; i++) {
            cur = edgeArr[i];
            if (cur != pre) {
                int scc1 = (int)((unsigned long long) cur >> 32);
                int scc2 = (int)(cur & 0xffffffffLL);
                indegree[scc2]++;
                addEdge(scc1, scc2);
                pre = cur;
            }
        }
    }

    // 孤立 SCC：单点、入度 0、直接后继的入度都 > 1
    // （这样它的后继可以由别人问出来，最后一个问它就能白嫖）
    static bool isolated(int i) {
        if (indegree[i] > 0 || sccSiz[i] > 1) {
            return false;
        }
        if (head[i] == 0) {
            return true;
        }
        for (int ee = head[i]; ee > 0; ee = nxt[ee]) {
            int v = to[ee];
            if (indegree[v] == 1) {
                return false;
            }
        }
        return true;
    }

    static double compute() {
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
        return 1.0 - (double) inZero / n;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code09_KillingGame1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            // C::tarjan1(i);
            C::tarjan2(i);
        }
    }
    C::condense();
    double ans = C::compute();
    printf("%.6f\n", ans);
    return 0;
}
#endif