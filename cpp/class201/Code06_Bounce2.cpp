// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code06_Bounce2
// 题目：弹飞绵羊 · 洛谷 P3203 [HNOI2010] 弹飞绵羊
//   和 Code06_Bounce1 同一道题、同一套逻辑：
//   Bounce1 是 java 版（类 + 静态数组），Bounce2 是作者给的 C++ 版（全局数组 + 自由函数）。
//   原 java 文件里这段 C++ 整段被 // 注掉了，这里恢复成能直接编译的 cpp。
//   注意作者在 splay 里把内层计数变量从 siz 改名成 size，避开和外层 siz 数组重名。
// 题目链接：https://www.luogu.com.cn/problem/P3203
// 原文件  ：src/class201/Code06_Bounce2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Bounce2.cpp -o Code06_Bounce2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200002;
int n, m;
int force[MAXN];

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
int sta[MAXN];
bool rev[MAXN];

int siz[MAXN];

void up(int x) {
    siz[x] = siz[ls[x]] + siz[rs[x]] + 1;
}

bool isroot(int x) {
    return ls[fa[x]] != x && rs[fa[x]] != x;
}

int lr(int x) {
    return ls[fa[x]] == x ? 0 : 1;
}

void reverse(int x) {
    if (x != 0) {
        swap(ls[x], rs[x]);
        rev[x] = !rev[x];
    }
}

void down(int x) {
    if (rev[x]) {
        reverse(ls[x]);
        reverse(rs[x]);
        rev[x] = false;
    }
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
    int size = 0;
    sta[++size] = x;
    for (int y = x; !isroot(y); y = fa[y]) {
        sta[++size] = fa[y];
    }
    while (size != 0) {
        down(sta[size--]);
    }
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

void access(int x) {
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        rs[x] = y;
        up(x);
    }
}

void makeroot(int x) {
    access(x);
    splay(x);
    reverse(x);
}

int findroot(int x) {
    access(x);
    splay(x);
    down(x);
    while (ls[x] != 0) {
        x = ls[x];
        down(x);
    }
    splay(x);
    return x;
}

void split(int x, int y) {
    makeroot(x);
    access(y);
    splay(y);
}

void link(int x, int y) {
    makeroot(x);
    if (findroot(y) != x) {
        fa[x] = y;
    }
}

void cut(int x, int y) {
    makeroot(x);
    if (findroot(y) == x && fa[y] == x && ls[y] == 0 && rs[x] == y) {
        fa[y] = rs[x] = 0;
        up(x);
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int x = 1; x <= n + 1; x++) {
        siz[x] = 1;
    }
    for (int x = 1; x <= n; x++) {
        cin >> force[x];
        link(x, min(x + force[x], n + 1));
    }
    cin >> m;
    for (int i = 1, op, x, y; i <= m; i++) {
        cin >> op;
        cin >> x;
        x++;
        if (op == 1) {
            split(x, n + 1);
            cout << siz[n + 1] - 1 << "\n";
        } else {
            cin >> y;
            cut(x, min(x + force[x], n + 1));
            force[x] = y;
            link(x, min(x + force[x], n + 1));
        }
    }
    return 0;
}
#endif