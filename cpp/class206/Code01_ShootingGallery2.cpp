// ============================================================
// 第 206 集【挺难】K-D树的删除操作、树套树、优化建图  ·  Code01_ShootingGallery2
// 题目：射击场 · 洛谷 CF44G / Codeforces 44G
//   每个靶子是 x 范围 [l, r]、y 范围 [d, u] 的矩形，另有 z 值（深度）。
//   n 个靶子、m 发子弹，子弹给出 (x, y)，沿 z 轴前进，击中它路上
//   第一个还活着的靶子，然后子弹和靶子一起消失。
//   按子弹编号输出它打掉的靶子编号，没打到输出 0。
// 题目链接：https://www.luogu.com.cn/problem/CF44G
//          https://codeforces.com/problemset/problem/44/G
// 原文件  ：src/class206/Code01_ShootingGallery2.java
//           （原文件整份是注释掉的 C++ 版，这里恢复成可编译的 cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_ShootingGallery2.cpp -o Code01_2
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
//           和 Code01_ShootingGallery1 逻辑完全一样，区别只有一处：
//           建树用 nth_element 一次选中间，不再手写 partition + 随机选择。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Target {
    int l, r, d, u, z, id;
};

bool ZCmp(Target x, Target y) {
    return x.z < y.z;
}

const int MAXN = 100001;
const int INF = 1 << 30;
int n, m;

Target target[MAXN];

int x[MAXN];
int y[MAXN];
int cntkdt;
int root;
int ls[MAXN];
int rs[MAXN];

bool alive[MAXN];
int aliveSiz[MAXN];

int xmin[MAXN];
int xmax[MAXN];
int ymin[MAXN];
int ymax[MAXN];

int idmin[MAXN];

double ALPHA = 0.7;
int top;
int topFather;
int topSide;
int topDimension;
int arr[MAXN];
int treeSiz;

int bullet;
int ans[MAXN];

int init(int qx, int qy) {
    cntkdt++;
    x[cntkdt] = qx;
    y[cntkdt] = qy;
    ls[cntkdt] = rs[cntkdt] = 0;
    alive[cntkdt] = true;
    aliveSiz[cntkdt] = 1;
    xmin[cntkdt] = xmax[cntkdt] = qx;
    ymin[cntkdt] = ymax[cntkdt] = qy;
    idmin[cntkdt] = cntkdt;
    return cntkdt;
}

void maintain(int i) {
    int l = ls[i];
    int r = rs[i];
    if (alive[i]) {
        aliveSiz[i] = 1 + aliveSiz[l] + aliveSiz[r];
        xmin[i] = xmax[i] = x[i];
        ymin[i] = ymax[i] = y[i];
        idmin[i] = i;
    } else {
        aliveSiz[i] = aliveSiz[l] + aliveSiz[r];
        xmin[i] = ymin[i] = INF;
        xmax[i] = ymax[i] = -INF;
        idmin[i] = INF;
    }
    if (aliveSiz[l] != 0) {
        xmin[i] = min(xmin[i], xmin[l]);
        xmax[i] = max(xmax[i], xmax[l]);
        ymin[i] = min(ymin[i], ymin[l]);
        ymax[i] = max(ymax[i], ymax[l]);
        idmin[i] = min(idmin[i], idmin[l]);
    }
    if (aliveSiz[r] != 0) {
        xmin[i] = min(xmin[i], xmin[r]);
        xmax[i] = max(xmax[i], xmax[r]);
        ymin[i] = min(ymin[i], ymin[r]);
        ymax[i] = max(ymax[i], ymax[r]);
        idmin[i] = min(idmin[i], idmin[r]);
    }
}

int compareNode(int i, int j, int dimension) {
    int v1 = dimension == 0 ? x[i] : y[i];
    int v2 = dimension == 0 ? x[j] : y[j];
    return v1 != v2 ? (v1 < v2 ? -1 : 1) : (i - j);
}

struct Cmp {
    int dimension;

    bool operator()(int a, int b) const {
        return compareNode(a, b, dimension) < 0;
    }
};

int build(int l, int r, int dimension) {
    if (l > r) {
        return 0;
    }
    int mid = (l + r) >> 1;
    nth_element(arr + l, arr + mid, arr + r + 1, Cmp{dimension});
    int rt = arr[mid];
    ls[rt] = build(l, mid - 1, dimension ^ 1);
    rs[rt] = build(mid + 1, r, dimension ^ 1);
    maintain(rt);
    return rt;
}

bool balance(int i) {
    return ALPHA * aliveSiz[i] >= max(aliveSiz[ls[i]], aliveSiz[rs[i]]);
}

void dfs(int i) {
    if (i != 0 && aliveSiz[i] != 0) {
        if (alive[i]) {
            arr[++treeSiz] = i;
        }
        dfs(ls[i]);
        dfs(rs[i]);
    }
}

void rebuild() {
    if (top != 0) {
        treeSiz = 0;
        dfs(top);
        int newRoot = build(1, treeSiz, topDimension);
        if (topFather == 0) {
            root = newRoot;
        } else if (topSide == 1) {
            ls[topFather] = newRoot;
        } else {
            rs[topFather] = newRoot;
        }
    }
}

int add(int insertNode, int u, int fa, int side, int dimension) {
    if (u == 0 || aliveSiz[u] == 0) {
        return insertNode;
    }
    if (compareNode(insertNode, u, dimension) <= 0) {
        ls[u] = add(insertNode, ls[u], u, 1, dimension ^ 1);
    } else {
        rs[u] = add(insertNode, rs[u], u, 2, dimension ^ 1);
    }
    maintain(u);
    if (!balance(u)) {
        top = u;
        topFather = fa;
        topSide = side;
        topDimension = dimension;
    }
    return u;
}

void add(int qx, int qy) {
    top = topFather = topSide = topDimension = 0;
    int insertNode = init(qx, qy);
    root = add(insertNode, root, 0, 0, 0);
    rebuild();
}

void remove(int removeNode, int u, int fa, int side, int dimension) {
    if (u == removeNode) {
        alive[u] = false;
    } else if (compareNode(removeNode, u, dimension) <= 0) {
        remove(removeNode, ls[u], u, 1, dimension ^ 1);
    } else {
        remove(removeNode, rs[u], u, 2, dimension ^ 1);
    }
    maintain(u);
    if (!balance(u)) {
        top = u;
        topFather = fa;
        topSide = side;
        topDimension = dimension;
    }
}

void remove(int removeNode) {
    top = topFather = topSide = topDimension = 0;
    remove(removeNode, root, 0, 0, 0);
    rebuild();
}

void query(int ql, int qr, int qd, int qu, int i) {
    if (i == 0 || aliveSiz[i] == 0 || idmin[i] >= bullet) {
        return;
    }
    if (xmax[i] < ql || qr < xmin[i] || ymax[i] < qd || qu < ymin[i]) {
        return;
    }
    if (ql <= xmin[i] && xmax[i] <= qr && qd <= ymin[i] && ymax[i] <= qu) {
        bullet = min(bullet, idmin[i]);
        return;
    }
    if (alive[i] && ql <= x[i] && x[i] <= qr && qd <= y[i] && y[i] <= qu) {
        bullet = min(bullet, i);
    }
    int l = ls[i];
    int r = rs[i];
    if (idmin[l] < idmin[r]) {
        query(ql, qr, qd, qu, l);
        query(ql, qr, qd, qu, r);
    } else {
        query(ql, qr, qd, qu, r);
        query(ql, qr, qd, qu, l);
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> target[i].l >> target[i].r >> target[i].d >> target[i].u >> target[i].z;
        target[i].id = i;
    }
    xmin[0] = ymin[0] = INF;
    xmax[0] = ymax[0] = -INF;
    idmin[0] = INF;
    cin >> m;
    for (int i = 1, qx, qy; i <= m; i++) {
        cin >> qx >> qy;
        add(qx, qy);
    }
    sort(target + 1, target + n + 1, ZCmp);
    for (int k = 1; k <= n; k++) {
        bullet = INF;
        query(target[k].l, target[k].r, target[k].d, target[k].u, root);
        if (bullet != INF) {
            ans[bullet] = target[k].id;
            remove(bullet);
        }
    }
    for (int i = 1; i <= m; i++) {
        cout << ans[i] << "\n";
    }
    return 0;
}
#endif