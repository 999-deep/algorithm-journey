// ============================================================
// 第 202 集【挺难】动态树LCT · Code07_Flight2
// 题目：航线规划 · 洛谷 P2542 [AHOI2005] 航线规划
// 题目链接：https://www.luogu.com.cn/problem/P2542
// 原文件  ：src/class202/Code07_Flight2.java
//            （该文件里是作者注释掉的 C++ 版本，此处整理成合法 cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Flight2.cpp -o Code07b
// 说明    ：与 Code07_Flight1.cpp 逻辑完全一样。区别只在边的哈希：
//            这份用 map<pair<int,int>,int>，1 号用 unordered_map<long long,int>。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int MAXN = 30001;
const int MAXM = 100001;
const int MAXQ = 40001;
int n, m, q;

int ex[MAXM];
int ey[MAXM];

int qop[MAXQ];
int qx[MAXQ];
int qy[MAXQ];

int queryAns[MAXQ];
int queryCnt;

bool deleted[MAXM];
map<pair<int, int>, int> edgeMap;

int father[MAXN];

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
bool rev[MAXN];
int sta[MAXN];

int ebcc[MAXN];

int find(int x) {
    if (x != father[x]) {
        father[x] = find(father[x]);
    }
    return father[x];
}

void up(int x) {
    ebcc[x] = ebcc[ls[x]] + ebcc[rs[x]] + 1;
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
    x = find(x);
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        rs[x] = y;
        up(x);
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

void split(int x, int y) {
    makeroot(x);
    access(y);
    splay(y);
}

void condense(int x, int root) {
    if (x != 0) {
        father[x] = root;
        condense(ls[x], root);
        condense(rs[x], root);
    }
}

void link(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) {
        return;
    }
    makeroot(x);
    if (findroot(y) != x) {
        fa[x] = y;
    } else {
        condense(rs[x], x);
        rs[x] = 0;
        up(x);
    }
}

pair<int, int> key(int x, int y) {
    int a = min(x, y);
    int b = max(x, y);
    return {a, b};
}

void prepare() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        ebcc[i] = 1;
    }
    for (int i = 1; i <= m; i++) {
        edgeMap[key(ex[i], ey[i])] = i;
    }
    for (int i = 1; i <= q; i++) {
        if (qop[i] == 0) {
            deleted[edgeMap[key(qx[i], qy[i])]] = true;
        } else {
            queryCnt++;
        }
    }
    for (int i = 1; i <= m; i++) {
        if (!deleted[i]) {
            link(ex[i], ey[i]);
        }
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> ex[i] >> ey[i];
    }
    int op;
    cin >> op;
    while (op != -1) {
        qop[++q] = op;
        cin >> qx[q] >> qy[q];
        cin >> op;
    }
    prepare();
    for (int i = q, j = queryCnt; i >= 1; i--) {
        int x = find(qx[i]);
        int y = find(qy[i]);
        if (qop[i] == 0) {
            link(x, y);
        } else {
            if (x == y) {
                queryAns[j--] = 0;
            } else {
                split(x, y);
                queryAns[j--] = ebcc[y] - 1;
            }
        }
    }
    for (int i = 1; i <= queryCnt; i++) {
        cout << queryAns[i] << "\n";
    }
    return 0;
}
#endif