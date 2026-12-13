// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code05_OTOCI2
// 题目：群岛 · 洛谷 P4312 [COCI2009] OTOCI
//   和 Code05_OTOCI1 同一道题、同一套逻辑：
//   OTOCI1 是 java 版（类 + 静态数组），OTOCI2 是作者给的 C++ 版（全局数组 + 自由函数）。
//   原 java 文件里这段 C++ 整段被 // 注掉了，这里恢复成能直接编译的 cpp；
//   cut 在本题没有调用点，用 [[maybe_unused]] 标掉，保证 -Wall 下 0 warning。
// 题目链接：https://www.luogu.com.cn/problem/P4312
// 原文件  ：src/class201/Code05_OTOCI2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_OTOCI2.cpp -o Code05_OTOCI2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 30001;
int n, m;
int arr[MAXN];

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
int sta[MAXN];
bool rev[MAXN];

int sum[MAXN];

void up(int x) {
    sum[x] = sum[ls[x]] + sum[rs[x]] + arr[x];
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

[[maybe_unused]] void cut(int x, int y) {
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
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        sum[i] = arr[i];
    }
    cin >> m;
    string op;
    int x, y;
    for (int i = 1; i <= m; i++) {
        cin >> op >> x >> y;
        if (op == "bridge") {
            if (findroot(x) == findroot(y)) {
                cout << "no" << "\n";
            } else {
                cout << "yes" << "\n";
                link(x, y);
            }
        } else if (op == "penguins") {
            splay(x);
            arr[x] = y;
            up(x);
        } else {
            if (findroot(x) != findroot(y)) {
                cout << "impossible" << "\n";
            } else {
                split(x, y);
                cout << sum[y] << "\n";
            }
        }
    }
    return 0;
}
#endif