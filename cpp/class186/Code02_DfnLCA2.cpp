// ============================================================
// 第 186 集 dfn 序求 LCA · Code02_DfnLCA2
// 题目：最近公共祖先（LCA）· 洛谷 P3379
//   n 个点、n-1 条边的树，给定树头 root；m 次询问 u v，输出 u 和 v 的最近公共祖先。
//   1 <= n, m <= 5 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3379
// 原文件  ：src/class186/Code02_DfnLCA2.java（同一份逻辑的 C++ 版，原文整段注释）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DfnLCA2.cpp -o Code02_DfnLCA2
// 说明    ：ACM 模式，直接提交即可。
//           同样是递归版 dfs，深链（n = 5 * 10^5）默认栈会爆，
//           要么开大栈，要么换 Code02_DfnLCA1 里的手写栈迭代版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// dfn序求LCA，C++版
// 一共有n个节点，给定n-1条边，所有节点组成一棵树，给定树头root
// 一共有m条查询，格式 u v : 打印u和v的最低公共祖先
// 1 <= n、m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3379
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

const int MAXN = 500001;

const int MAXP = 20;

int n, m, root;

// 链式前向星建图
int headg[MAXN];

int nextg[MAXN << 1];

int tog[MAXN << 1];

int cntg;

// dfn 序 + ST 表
int dfn[MAXN];

int lg2[MAXN];

int rmq[MAXN][MAXP];

int cntDfn;

void addEdge(int u, int v) {
    nextg[++cntg] = headg[u];
    tog[cntg] = v;
    headg[u] = cntg;
}

int getUp(int x, int y) {
    return dfn[x] < dfn[y] ? x : y;
}

// 每个点只记一次，记的是它的父亲
void dfs(int u, int fa) {
    dfn[u] = ++cntDfn;
    rmq[dfn[u]][0] = fa;
    for (int e = headg[u]; e > 0; e = nextg[e]) {
        int v = tog[e];
        if (v != fa) {
            dfs(v, u);
        }
    }
}

void buildRmq() {
    dfs(root, 0);
    for (int i = 2; i <= n; i++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int pre = 0, cur = 1; cur <= lg2[n]; pre++, cur++) {
        for (int i = 1; i + (1 << cur) - 1 <= n; i++) {
            rmq[i][cur] = getUp(rmq[i][pre], rmq[i + (1 << pre)][pre]);
        }
    }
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

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> root;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    buildRmq();
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        cout << getLCA(u, v) << '\n';
    }
    return 0;
}
#endif