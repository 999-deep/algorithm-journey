// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code04_QTREE5_2
// 题目：QTREE5 - Query on a tree V · 洛谷 SP2939 / SPOJ QTREE5
//   与 Code04_QTREE5_1 同一份算法，本文件是原作者在 java 里
//   以注释形式给出的 C++ 版本，去注释后整理成合法代码（全局数组写法）。
//   原题卡常数，这一份才是能过题的实现。
// 题目链接：https://www.luogu.com.cn/problem/SP2939
//           https://www.spoj.com/problems/QTREE5/
// 原文件  ：src/class204/Code04_QTREE5_2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_QTREE5_2.cpp -o Code04_2
// 注意    ：dfs 递归深度 = 树高，链状数据约 1e5 层，本机测试用小 n。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
const int INF = 1000000001;
int n, q;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg;

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];

int color[MAXN];
int siz[MAXN];
int lm[MAXN];
int rm[MAXN];

multiset<int> vir[MAXN];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

int getmin(int x) {
    if (vir[x].empty()) {
        return INF;
    }
    return *vir[x].begin();
}

void up(int x) {
    siz[x] = siz[ls[x]] + siz[rs[x]] + 1;
    int l1 = lm[ls[x]];
    int l2 = siz[ls[x]] + (color[x] == 1 ? 0 : getmin(x) + 1);
    int l3 = siz[ls[x]] + 1 + lm[rs[x]];
    lm[x] = min(l1, min(l2, l3));
    int r1 = rm[rs[x]];
    int r2 = siz[rs[x]] + (color[x] == 1 ? 0 : getmin(x) + 1);
    int r3 = siz[rs[x]] + 1 + rm[ls[x]];
    rm[x] = min(r1, min(r2, r3));
}

bool isroot(int x) {
    return ls[fa[x]] != x && rs[fa[x]] != x;
}

int lr(int x) {
    return ls[fa[x]] == x ? 0 : 1;
}

void rotate(int x) {
    int f = fa[x], g = fa[f];
    if (lr(x) == 0) {
        ls[f] = rs[x];
        if (ls[f] != 0) {
            fa[ls[f]] = f;
        }
        rs[x] = f;
    } else {
        rs[f] = ls[x];
        if (rs[f] != 0) {
            fa[rs[f]] = f;
        }
        ls[x] = f;
    }
    if (!isroot(f)) {
        if (lr(f) == 0) {
            ls[g] = x;
        } else {
            rs[g] = x;
        }
    }
    fa[f] = x;
    fa[x] = g;
    up(f);
    up(x);
}

void splay(int x) {
    while (!isroot(x)) {
        int f = fa[x];
        if (!isroot(f)) {
            if (lr(x) == lr(f)) {
                rotate(f);
            } else {
                rotate(x);
            }
        }
        rotate(x);
    }
    up(x);
}

void access(int x) {
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        if (rs[x] != 0) {
            vir[x].insert(lm[rs[x]]);
        }
        if (y != 0) {
            vir[x].erase(vir[x].find(lm[y]));
        }
        rs[x] = y;
        up(x);
    }
}

void reverseColor(int x) {
    access(x);
    splay(x);
    color[x] ^= 1;
    up(x);
}

int query(int x) {
    access(x);
    splay(x);
    return rm[x] == INF ? -1 : rm[x];
}

void dfs(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    lm[u] = rm[u] = INF;
    for (int e = head[u]; e != 0; e = nxt[e]) {
        int v = to[e];
        if (v != f) {
            dfs(v, u);
            vir[u].insert(lm[v]);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    lm[0] = rm[0] = INF;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    dfs(1, 0);
    cin >> q;
    for (int i = 1, op, x; i <= q; i++) {
        cin >> op >> x;
        if (op == 0) {
            reverseColor(x);
        } else {
            cout << query(x) << "\n";
        }
    }
    return 0;
}