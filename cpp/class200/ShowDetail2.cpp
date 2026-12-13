// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  ShowDetail2
// 内容：仙人掌遍历和找环的模版 · 全局数组版
// 与 ShowDetail1 同内容，区别只是写成全局数组 + 普通函数
// （原 java 注释里给出的 C++ 参考实现就是这种写法，且同样没有 main）。
// 题目链接：无（配套讲解用的模版）
// 原文件  ：src/class200/ShowDetail2.java
// 编译    ：g++ -std=c++17 -O2 -Wall ShowDetail2.cpp -o ShowDetail2
// 说明    ：原 java 没有 main，这里补一个调试用 main 以便链接和验证。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
const int MAXM = 200001;

int head[MAXN];
int nxt[MAXM];
int to[MAXM];
int weight[MAXM];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;
int sta[MAXN];
int top;

int fromWeight[MAXN];

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    head[u] = cntg;
}

// 仙人掌的三种走法：
//   树边 + low[v] <  dfn[u]：v 能绕回 u 的祖先，这一支还挂在环上，继续往上递
//   树边 + low[v] >  dfn[u]：割边，v 这一支独立，弹栈
//   树边 + low[v] == dfn[u]：v 绕回到 u，u 是环顶，出栈就是一个完整的环
void tarjan(int u, int preEdge) {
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    // 原模版没写 cntg = 1，边编号从 1 开始会和 (e^1)==preEdge 的 0 哨兵撞车；
    // 真用的时候必须从 1 起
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
    return 0;
}