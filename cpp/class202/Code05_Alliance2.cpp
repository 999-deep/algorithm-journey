// ============================================================
// 第 202 集【挺难】动态树LCT · Code05_Alliance2
// 题目：星球联盟 · 洛谷 P10657 [国家集训队] 星球联盟
// 题目链接：https://www.luogu.com.cn/problem/P10657
// 原文件  ：src/class202/Code05_Alliance2.java
//            （该文件里是作者注释掉的 C++ 版本，此处整理成合法 cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Alliance2.cpp -o Code05b
// 说明    ：与 Code05_Alliance1.cpp 逻辑完全一样，只是全局数组 + 自由函数
//            的写法，作者原版。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200001;
int n, m, p;

int father[MAXN];

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
bool rev[MAXN];
int sta[MAXN];

int nodeCnt[MAXN];

int find(int x) {
    if (x != father[x]) {
        father[x] = find(father[x]);
    }
    return father[x];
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
    x = find(x);
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        rs[x] = y;
        fa[x] = find(fa[x]);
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

void condense(int x, int root) {
    if (x != 0) {
        father[x] = root;
        nodeCnt[root] += nodeCnt[x];
        condense(ls[x], root);
        condense(rs[x], root);
    }
}

int link(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) {
        return nodeCnt[x];
    }
    makeroot(x);
    if (findroot(y) != x) {
        fa[x] = y;
        return -1;
    } else {
        condense(rs[x], x);
        rs[x] = 0;
        return nodeCnt[x];
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> p;
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        nodeCnt[i] = 1;
    }
    for (int i = 1, x, y; i <= m; i++) {
        cin >> x >> y;
        link(x, y);
    }
    for (int i = 1, x, y; i <= p; i++) {
        cin >> x >> y;
        int ans = link(x, y);
        if (ans == -1) {
            cout << "No\n";
        } else {
            cout << ans << "\n";
        }
    }
    return 0;
}
#endif