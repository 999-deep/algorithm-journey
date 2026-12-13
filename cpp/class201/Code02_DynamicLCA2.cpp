// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code02_DynamicLCA2
// 题目：动态树 LCA · 洛谷 SP8791 / SPOJ DYNALCA
//   和 Code02_DynamicLCA1 同一道题、同一套逻辑：
//   LCT1 是 java 版（类 + 静态数组），LCT2 是作者给的 C++ 版（全局数组 + 自由函数）。
//   原 java 文件里这段 C++ 整段被 // 注掉了，这里恢复成能直接编译的 cpp。
// 题目链接：https://www.luogu.com.cn/problem/SP8791
// 原文件  ：src/class201/Code02_DynamicLCA2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DynamicLCA2.cpp -o Code02_DynamicLCA2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
int n, m;

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];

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
}

int access(int x) {
    int ans = 0;
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        rs[x] = y;
        ans = x;
    }
    return ans;
}

void makeson(int x, int y) {
    access(x);
    splay(x);
    fa[x] = y;
}

void cutfa(int x) {
    access(x);
    splay(x);
    fa[ls[x]] = 0;
    ls[x] = 0;
}

int lca(int x, int y) {
    if (x == y) {
        return x;
    }
    access(x);
    return access(y);
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, x, y; i <= m; i++) {
        string op;
        cin >> op;
        if (op == "link") {
            cin >> x >> y;
            makeson(x, y);
        } else if (op == "cut") {
            cin >> x;
            cutfa(x);
        } else {
            cin >> x >> y;
            cout << lca(x, y) << "\n";
        }
    }
    return 0;
}
#endif