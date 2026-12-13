// ============================================================
// 第 202 集【挺难】动态树LCT · Code02_Coloring2
// 题目：染色 · 洛谷 P2486 [SDOI2011] 染色
// 题目链接：https://www.luogu.com.cn/problem/P2486
// 原文件  ：src/class202/Code02_Coloring2.java
//            （该文件里是作者注释掉的 C++ 版本，此处整理成合法 cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Coloring2.cpp -o Code02b
// 说明    ：与 Code02_Coloring1.cpp 逻辑完全一样，只是全局数组 + 自由函数
//            的写法，作者原版。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100001;
int n, m;

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
int sta[MAXN];
bool rev[MAXN];

int arr[MAXN];
int colorAns[MAXN];
int lcolor[MAXN];
int rcolor[MAXN];

int colorTag[MAXN];

void up(int x) {
    lcolor[x] = ls[x] == 0 ? arr[x] : lcolor[ls[x]];
    rcolor[x] = rs[x] == 0 ? arr[x] : rcolor[rs[x]];
    colorAns[x] = colorAns[ls[x]] + colorAns[rs[x]] + 1;
    if (ls[x] != 0 && rcolor[ls[x]] == arr[x]) {
        colorAns[x]--;
    }
    if (rs[x] != 0 && arr[x] == lcolor[rs[x]]) {
        colorAns[x]--;
    }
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
        swap(lcolor[x], rcolor[x]);
        rev[x] = !rev[x];
    }
}

void effect(int x, int c) {
    if (x != 0) {
        arr[x] = c;
        lcolor[x] = c;
        rcolor[x] = c;
        colorAns[x] = 1;
        colorTag[x] = c;
    }
}

void down(int x) {
    if (rev[x]) {
        reverse(ls[x]);
        reverse(rs[x]);
        rev[x] = false;
    }
    if (colorTag[x] != 0) {
        effect(ls[x], colorTag[x]);
        effect(rs[x], colorTag[x]);
        colorTag[x] = 0;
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
    int siz = 0;
    sta[++siz] = x;
    for (int y = x; !isroot(y); y = fa[y]) {
        sta[++siz] = fa[y];
    }
    while (siz != 0) {
        down(sta[siz--]);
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

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        lcolor[i] = arr[i];
        rcolor[i] = arr[i];
        colorAns[i] = 1;
    }
    for (int i = 1, x, y; i < n; i++) {
        cin >> x >> y;
        link(x, y);
    }
    for (int i = 1, x, y, c; i <= m; i++) {
        string op;
        cin >> op;
        if (op == "C") {
            cin >> x >> y >> c;
            split(x, y);
            effect(y, c);
        } else {
            cin >> x >> y;
            split(x, y);
            cout << colorAns[y] << "\n";
        }
    }
    return 0;
}
#endif