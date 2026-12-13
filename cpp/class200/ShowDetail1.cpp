// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  ShowDetail1
// 内容：仙人掌遍历和找环的模版（原 java 没有 main，只是一个骨架）
// 题目链接：无（配套讲解用的模版）
// 原文件  ：src/class200/ShowDetail1.java
// 编译    ：g++ -std=c++17 -O2 -Wall ShowDetail1.cpp -o ShowDetail1
// 说明    ：原 java 没有 main，C++ 链接时必须有 main，
//           所以这里补了一个调试用 main：读 n、m 和 m 条边，跑一遍 tarjan，
//           打印每个点的 dfn / low / fromWeight / 栈里剩下的点。
//           三种情况（没扎口袋 / 割边 / 环）的「处理」原样留空，讲课时往里填。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct ShowDetail1 {

    static const int MAXN = 100001;
    static const int MAXM = 200001;

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int weight[MAXM];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int top;

    inline static int fromWeight[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 仙人掌 tarjan 骨架，关键点：
    //   (e ^ 1) == preEdge  跳过自己进来的那条反向边
    //   dfn[v] == 0         走树边，回来以后按 low[v] 和 dfn[u] 的关系分三种
    //   dfn[v] <  dfn[u]    回边（往上指的），把 dfn[v] 塞进 low[u]
    //   dfn[v] >  dfn[u]    弃边（往下指的），什么也不做
    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) continue;
            int v = to[e], w = weight[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                fromWeight[v] = w; // 设置 v 的 from 信息
                if (low[v] < dfn[u]) { // 没有扎起口袋
                    low[u] = min(low[u], low[v]);
                } else if (low[v] > dfn[u]) {
                    // 发现割边，实现有关割边的处理
                    top--;
                } else {
                    // 发现了环，实现有关环的处理
                }
            } else {
                if (dfn[v] < dfn[u]) { // 发现回边
                    fromWeight[v] = w; // 闭合边的信息给入环节点
                    low[u] = min(low[u], dfn[v]);
                }
                // 如果发现弃边，一般什么也不做
            }
        }
    }

    static void solve() {
        int n, m;
        cin >> n >> m;
        // 原模版没写 cntg = 1，边编号会从 1 开始，和 (e^1)==preEdge 的 0 哨兵撞车；
        // 真正用它的时候必须从 1 起，这里补上
        cntg = 1;
        for (int i = 1, u, v, w; i <= m; i++) {
            cin >> u >> v >> w;
            addEdge(u, v, w);
            addEdge(v, u, w);
        }
        tarjan(1, 0);
        for (int i = 1; i <= n; i++) {
            cout << i << " dfn=" << dfn[i] << " low=" << low[i]
                 << " fromWeight=" << fromWeight[i] << "\n";
        }
        cout << "stack :";
        for (int i = 1; i <= top; i++) {
            cout << " " << sta[i];
        }
        cout << "\n";
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ShowDetail1::solve();
    return 0;
}