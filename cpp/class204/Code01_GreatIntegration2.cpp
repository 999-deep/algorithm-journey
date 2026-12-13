// ============================================================
// 第 204 集【挺难】LCT 动态树  ·  Code01_GreatIntegration2
// 题目：大融合 · 洛谷 P4219
//   与 Code01_GreatIntegration1 完全同一份算法，本文件是原作者
//   在 java 文件里以注释形式给出的 C++ 版本，去注释后整理成合法代码。
//   区别只在写法：这里用全局数组 + 普通函数（原 C++ 风格），
//   编号 1 那份用 struct 成员（原 java 翻译风格）。
// 题目链接：https://www.luogu.com.cn/problem/P4219
// 原文件  ：src/class204/Code01_GreatIntegration2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_GreatIntegration2.cpp -o Code01_2
// 说明    ：ACM 模式，提交时不需要改类名（本身就是 C++）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
int n, q;

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
bool rev[MAXN];
int sta[MAXN];

int vir[MAXN];
int sum[MAXN];

void up(int x) {
    sum[x] = sum[ls[x]] + sum[rs[x]] + vir[x] + 1;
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
        vir[x] += sum[rs[x]];
        vir[x] -= sum[y];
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
        access(y);
        splay(y);
        fa[x] = y;
        vir[y] += sum[x];
        up(y);
    }
}

void cut(int x, int y) {
    makeroot(x);
    if (findroot(y) == x && fa[y] == x && ls[y] == 0 && rs[x] == y) {
        fa[y] = rs[x] = 0;
        up(x);
    }
}

long long query(int x, int y) {
    cut(x, y);
    makeroot(x);
    int sizx = sum[x];
    makeroot(y);
    int sizy = sum[y];
    link(x, y);
    return 1LL * sizx * sizy;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        sum[i] = 1;
    }
    for (int i = 1; i <= q; i++) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'A') {
            link(x, y);
        } else {
            cout << query(x, y) << "\n";
        }
    }
    return 0;
}