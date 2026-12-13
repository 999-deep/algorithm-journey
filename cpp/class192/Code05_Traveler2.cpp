// ============================================================
// 第 192 集【挺难】边双缩点的更多题  ·  Code05_Traveler2
// 题目：旅行家（C++ 版）· 洛谷 P7924
//   无向图，点有点权；q 次操作 (x, y) 表示把 x 到 y 的所有路径都走一遍，
//   点权只算一次收益，问总收益。边双缩点 + 树上差分 + RMQ 求 LCA。
// 题目链接：https://www.luogu.com.cn/problem/P7924
// 原文件  ：src/class192/Code05_Traveler2.java
//          （原 java 里这份 C++ 是整体注释掉的，这里整理成可直接编译的 cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Traveler2.cpp -o Code05_2
// 说明    ：这份是原作者的递归版 tarjan，n = 5*10^5 时会爆栈，
//          本地验证大数据请加 -Wl,--stack=268435456；
//          想直接交题用 Code05_Traveler1 里的迭代版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 旅行家，C++版
// 给定一张无向图，一共n个点、m条边，每个点给定点权，保证所有点连通
// 一条路径要求，点可以重复经过，边不能重复经过
// 一共有q条操作，格式 x y : 从点x到点y所有可能的路径都走一遍
// 一共q条操作，可能涉及非常多的路径，如果一条路径通过了某个点
// 该点的点权就算入收益，但是以后再有其他路径通过该点，不重复获得收益
// 打印总收益是多少
// 1 <= n <= 5 * 10^5
// 1 <= m <= 2 * 10^6
// 1 <= q <= 10^6

const int MAXN = 500001;
const int MAXM = 2000001;
const int MAXP = 20;
int n, m, q;
int arr[MAXN];
int a[MAXM];
int b[MAXM];

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int belong[MAXN];
int sum[MAXN];
int ebccCnt;

int lg2[MAXN];
int rmq[MAXN][MAXP];

int useCnt[MAXN];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

// 递归深度最坏 5*10^5，本地跑大数据请加 -Wl,--stack=268435456
void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) {
            continue;
        }
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan(v, e);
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

void condense() {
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

int getUp(int x, int y) {
    return dfn[x] < dfn[y] ? x : y;
}

// 递归深度最坏 5*10^5，同样需要大栈
void dfs(int u, int fa) {
    dfn[u] = ++cntd;
    rmq[dfn[u]][0] = fa;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa) {
            dfs(v, u);
        }
    }
}

void buildRmq() {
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

int getFather(int x) {
    return rmq[dfn[x]][0];
}

int getLCA(int x, int y) {
    if (x == y) {
        return x;
    }
    x = dfn[x];
    y = dfn[y];
    if (x > y) {
        swap(x, y);
    }
    x++;
    int k = lg2[y - x + 1];
    return getUp(rmq[x][k], rmq[y - (1 << k) + 1][k]);
}

void dfsOnTree(int u, int fa) {
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa) {
            dfsOnTree(v, u);
            useCnt[u] += useCnt[v];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cntg = 1;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
    }
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i];
        addEdge(a[i], b[i]);
        addEdge(b[i], a[i]);
    }
    tarjan(1, 0);
    condense();
    buildRmq();
    cin >> q;
    for (int i = 1, x, y, xylca, lcafa; i <= q; i++) {
        cin >> x >> y;
        x = belong[x];
        y = belong[y];
        xylca = getLCA(x, y);
        lcafa = getFather(xylca);
        useCnt[x]++;
        useCnt[y]++;
        useCnt[xylca]--;
        useCnt[lcafa]--;
    }
    dfsOnTree(1, 0);
    int ans = 0;
    for (int i = 1; i <= ebccCnt; i++) {
        if (useCnt[i] > 0) {
            ans += sum[i];
        }
    }
    cout << ans << "\n";
    return 0;
}