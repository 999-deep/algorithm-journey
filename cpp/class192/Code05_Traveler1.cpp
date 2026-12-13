// ============================================================
// 第 192 集【挺难】边双缩点的更多题  ·  Code05_Traveler1
// 题目：旅行家（java 版）· 洛谷 P7924
//   无向图，点有点权；q 次操作 (x, y) 表示把 x 到 y 的所有路径都走一遍，
//   点权只算一次收益，问总收益。边双缩点 + 树上差分 + RMQ 求 LCA。
// 题目链接：https://www.luogu.com.cn/problem/P7924
// 原文件  ：src/class192/Code05_Traveler1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Traveler1.cpp -o Code05_1
// 说明    ：原 java 保留了递归版 tarjan1 和迭代版 tarjan2，main 里调用 tarjan2，
//          但缩点后建欧拉序的 dfs 和树上差分的 dfsOnTree 仍然是递归的，
//          深度最坏 5*10^5（一条链），所以整份代码跑大数据还是得开大栈：
//          -Wl,--stack=268435456。实测 200000 点链：默认栈直接 0xC00000FD 崩，
//          开大栈后输出正确。递归不改迭代，仅在注释里说明。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 旅行家
// 给定一张无向图，一共n个点、m条边，每个点给定点权，保证所有点连通
// 一条路径要求，点可以重复经过，边不能重复经过
// 一共有q条操作，格式 x y : 从点x到点y所有可能的路径都走一遍
// 一共q条操作，可能涉及非常多的路径，如果一条路径通过了某个点
// 该点的点权就算入收益，但是以后再有其他路径通过该点，不重复获得收益
// 打印总收益是多少
// 1 <= n <= 5 * 10^5
// 1 <= m <= 2 * 10^6
// 1 <= q <= 10^6

// 保留原 Java 类名
struct Code05_Traveler1 {

    static const int MAXN = 500001;

    static const int MAXM = 2000001;

    static const int MAXP = 20;

    inline static int n, m, q;

    inline static int arr[MAXN];
    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sum[MAXN];
    inline static int ebccCnt;

    inline static int lg2[MAXN];
    inline static int rmq[MAXN][MAXP];

    inline static int useCnt[MAXN];

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stack[MAXN][4];
    inline static int u, preEdge, status, e;
    inline static int stacksize;

    static void push(int u, int preEdge, int status, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = preEdge;
        stack[stacksize][2] = status;
        stack[stacksize][3] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        preEdge = stack[stacksize][1];
        status = stack[stacksize][2];
        e = stack[stacksize][3];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版（n 很大时慎用，会爆栈，仅为对照保留）
    static void tarjan1(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v, e);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u]) {
            ebccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = ebccCnt;
                sum[ebccCnt] += arr[pop];
            } while (pop != u);
        }
    }

    // 迭代版：status = -1 表示刚进这个点，0/1 表示从子节点/回边返回
    static void tarjan2(int node, int pree) {
        stacksize = 0;
        push(node, pree, -1, -1);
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
                } else {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if ((e ^ 1) == preEdge) {
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, preEdge, 0, e);
                    push(v, e, -1, -1);
                } else {
                    push(u, preEdge, 1, e);
                }
            } else {
                if (dfn[u] == low[u]) {
                    ebccCnt++;
                    int pop;
                    do {
                        pop = sta[top--];
                        belong[pop] = ebccCnt;
                        sum[ebccCnt] += arr[pop];
                    } while (pop != u);
                }
            }
        }
    }

    static void condense() {
        cntg = 0;
        for (int i = 1; i <= ebccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int ebcc1 = belong[a[i]];
            int ebcc2 = belong[b[i]];
            if (ebcc1 != ebcc2) {
                addEdge(ebcc1, ebcc2);
                addEdge(ebcc2, ebcc1);
            }
        }
    }

    // 欧拉序 rmq：按 dfn 取较小（更早进入）的那个当祖先
    static int getUp(int x, int y) {
        return dfn[x] < dfn[y] ? x : y;
    }

    // 迭代版 tarjan 已经把 dfn 用完了，这里重新编号成欧拉序用的 dfn
    // 递归深度最坏 5*10^5（一条链），跑大数据要开大栈
    static void dfs(int u, int fa) {
        dfn[u] = ++cntd;
        rmq[dfn[u]][0] = fa;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs(v, u);
            }
        }
    }

    static void buildRmq() {
        cntd = 0;
        dfs(1, 0);
        for (int i = 2; i <= ebccCnt; i++) {
            lg2[i] = lg2[i >> 1] + 1;
        }
        for (int pre = 0, cur = 1; cur <= lg2[ebccCnt]; pre++, cur++) {
            for (int i = 1; i + (1 << cur) - 1 <= ebccCnt; i++) {
                rmq[i][cur] = getUp(rmq[i][pre], rmq[i + (1 << pre)][pre]);
            }
        }
    }

    static int getFather(int x) {
        return rmq[dfn[x]][0];
    }

    static int getLCA(int x, int y) {
        if (x == y) {
            return x;
        }
        x = dfn[x];
        y = dfn[y];
        if (x > y) {
            swap(x, y);
        }
        // 欧拉序里 dfn[x] 存的是进点顺序，区间是 (dfn[x], dfn[y]]
        x++;
        int k = lg2[y - x + 1];
        return getUp(rmq[x][k], rmq[y - (1 << k) + 1][k]);
    }

    // 递归深度最坏 5*10^5，同样要开大栈
    static void dfsOnTree(int u, int fa) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfsOnTree(v, u);
                useCnt[u] += useCnt[v];
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_Traveler1;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
        C::addEdge(C::b[i], C::a[i]);
    }
    // C::tarjan1(1, 0);
    C::tarjan2(1, 0);
    C::condense();
    C::buildRmq();
    cin >> C::q;
    for (int i = 1, x, y, xylca, lcafa; i <= C::q; i++) {
        cin >> x >> y;
        x = C::belong[x];
        y = C::belong[y];
        // 树上差分：路径 (x, y) 上的点各加 1
        xylca = C::getLCA(x, y);
        lcafa = C::getFather(xylca);
        C::useCnt[x]++;
        C::useCnt[y]++;
        C::useCnt[xylca]--;
        C::useCnt[lcafa]--;
    }
    C::dfsOnTree(1, 0);
    // 原 java 这里用 int，若点权很大总和可能溢出，保持原样
    int ans = 0;
    for (int i = 1; i <= C::ebccCnt; i++) {
        if (C::useCnt[i] > 0) {
            ans += C::sum[i];
        }
    }
    cout << ans << '\n';
    return 0;
}
#endif