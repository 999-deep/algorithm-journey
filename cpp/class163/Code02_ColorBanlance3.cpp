// 颜色平衡的子树，C++版
// 一共有n个节点，编号1~n，给定每个节点的颜色值和父亲节点编号
// 输入保证所有节点一定组成一棵树，并且1号节点是树头
// 如果一棵子树中，存在的每种颜色的节点个数都相同，这棵子树叫颜色平衡树
// 打印整棵树中有多少个子树是颜色平衡树
// 1 <= n、颜色值 <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P9233
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
//
// 移植说明：
// 1）本文件是原 Java 里整段注释掉的 C++ 版本，原样放开，只补了一个 init() 供 tests.cpp 复用
// 2）和 ...1.cpp 是同一份递归逻辑（深链要加 -Wl,--stack,268435456）；
//    作者说「C++版可以通过所有测试用例」，指的就是递归版在 C++ 里栈够大
// 3）本文件同样保留 <bits/stdc++.h> + using namespace std，因为它是作者原文

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200001;
int n;
int color[MAXN];
int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cnt = 0;
int siz[MAXN];
int son[MAXN];
int colorCnt[MAXN];
int colorNum[MAXN];
int ans = 0;

void addEdge(int u, int v) {
    nxt[++cnt] = head[u];
    to[cnt] = v;
    head[u] = cnt;
}

void dfs1(int u) {
    siz[u] = 1;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        dfs1(to[e]);
    }
    for (int e = head[u], v; e > 0; e = nxt[e]) {
        v = to[e];
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}

void effect(int u) {
    colorCnt[color[u]]++;
    colorNum[colorCnt[color[u]] - 1]--;
    colorNum[colorCnt[color[u]]]++;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        effect(to[e]);
    }
}

void cancel(int u) {
    colorCnt[color[u]]--;
    colorNum[colorCnt[color[u]] + 1]--;
    colorNum[colorCnt[color[u]]]++;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        cancel(to[e]);
    }
}

void dfs2(int u, int keep) {
    for (int e = head[u], v; e > 0; e = nxt[e]) {
        v = to[e];
        if (v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u] != 0) {
        dfs2(son[u], 1);
    }
    colorCnt[color[u]]++;
    colorNum[colorCnt[color[u]] - 1]--;
    colorNum[colorCnt[color[u]]]++;
    for (int e = head[u], v; e > 0; e = nxt[e]) {
        v = to[e];
        if (v != son[u]) {
            effect(v);
        }
    }
    if (colorCnt[color[u]] * colorNum[colorCnt[color[u]]] == siz[u]) {
        ans++;
    }
    if (keep == 0) {
        cancel(u);
    }
}

// 多组复用：把上一组留下的状态清干净
void init() {
    cnt = 0;
    ans = 0;
    memset(color, 0, sizeof(color));
    memset(head, 0, sizeof(head));
    memset(nxt, 0, sizeof(nxt));
    memset(to, 0, sizeof(to));
    memset(siz, 0, sizeof(siz));
    memset(son, 0, sizeof(son));
    memset(colorCnt, 0, sizeof(colorCnt));
    memset(colorNum, 0, sizeof(colorNum));
}

#ifndef NO_MAIN

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    init();
    for (int i = 1, father; i <= n; i++) {
        cin >> color[i] >> father;
        if (i != 1) {
            addEdge(father, i);
        }
    }
    dfs1(1);
    dfs2(1, 0);
    cout << ans << "\n";
    return 0;
}

#endif