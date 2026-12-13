// ============================================================
// 第 206 集【挺难】K-D树的删除操作、树套树、优化建图  ·  Code05_Jump2
// 题目：弹跳 · 洛谷 P5471
//   n 个点（编号 1~n，坐标 (x, y)），m 个弹跳装置，参数 p t l r d u：
//   装置在 p 号点，花 t 的时间可以跳到矩形 [l, r] × [d, u] 里的任意点。
//   从 1 号点出发，可重复起点、可重复用装置，保证能到所有点，
//   输出 1 号点分别到 2、3 ... n 号点的最短用时。
// 题目链接：https://www.luogu.com.cn/problem/P5471
// 原文件  ：src/class206/Code05_Jump2.java
//           （原文件整份是注释掉的 C++ 版，这里恢复成可编译的 cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Jump2.cpp -o Code05_2
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
//           和 Code05_Jump1 逻辑完全一样，建树改用 nth_element。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Jump {
    int t, l, r, d, u;
};

const int MAXN = 200001;
const int INF = 1 << 30;
int n, m, w, h;

int x[MAXN];
int y[MAXN];
int arr[MAXN];

Jump jump[MAXN];

int root;
int ls[MAXN];
int rs[MAXN];
int xmin[MAXN];
int xmax[MAXN];
int ymin[MAXN];
int ymax[MAXN];

int headg[MAXN];
int nextg[MAXN];
int tog[MAXN];
int cntg;

int headj[MAXN];
int nextj[MAXN];
int toj[MAXN];
int cntj;

int dist[MAXN];
bool vis[MAXN];

struct HeapNode {
    int dist;
    int id;

    bool operator<(const HeapNode &other) const {
        return dist > other.dist;
    }
};

priority_queue<HeapNode> heap;

void addEdge(int u, int v) {
    nextg[++cntg] = headg[u];
    tog[cntg] = v;
    headg[u] = cntg;
}

void addJump(int p, int j) {
    nextj[++cntj] = headj[p];
    toj[cntj] = j;
    headj[p] = cntj;
}

void maintain(int i) {
    xmin[i] = min(x[i], min(xmin[ls[i]], xmin[rs[i]]));
    xmax[i] = max(x[i], max(xmax[ls[i]], xmax[rs[i]]));
    ymin[i] = min(y[i], min(ymin[ls[i]], ymin[rs[i]]));
    ymax[i] = max(y[i], max(ymax[ls[i]], ymax[rs[i]]));
}

int compareNode(int i, int j, int dimension) {
    ll v1 = dimension == 0 ? x[i] : y[i];
    ll v2 = dimension == 0 ? x[j] : y[j];
    return v1 == v2 ? 0 : v1 < v2 ? -1 : 1;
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
    addEdge(n + rt, rt);
    if (ls[rt] != 0) {
        addEdge(n + rt, n + ls[rt]);
    }
    if (rs[rt] != 0) {
        addEdge(n + rt, n + rs[rt]);
    }
    return rt;
}

void heapAdd(int d, int i) {
    if (!vis[i] && dist[i] > d) {
        dist[i] = d;
        heap.push({d, i});
    }
}

void jumpToRectangle(int jl, int jr, int jd, int ju, int jdist, int i) {
    if (i == 0) {
        return;
    }
    if (dist[n + i] <= jdist) {
        return;
    }
    if (xmax[i] < jl || jr < xmin[i] || ymax[i] < jd || ju < ymin[i]) {
        return;
    }
    if (jl <= xmin[i] && xmax[i] <= jr && jd <= ymin[i] && ymax[i] <= ju) {
        heapAdd(jdist, n + i);
        return;
    }
    if (jl <= x[i] && x[i] <= jr && jd <= y[i] && y[i] <= ju) {
        heapAdd(jdist, i);
    }
    jumpToRectangle(jl, jr, jd, ju, jdist, ls[i]);
    jumpToRectangle(jl, jr, jd, ju, jdist, rs[i]);
}

void dijkstra() {
    fill(dist + 1, dist + (n << 1) + 1, INF);
    dist[1] = 0;
    heap.push({0, 1});
    while (!heap.empty()) {
        HeapNode cur = heap.top();
        heap.pop();
        int d = cur.dist;
        int i = cur.id;
        if (!vis[i]) {
            vis[i] = true;
            if (i <= n) {
                for (int e = headj[i]; e > 0; e = nextj[e]) {
                    int j = toj[e];
                    jumpToRectangle(jump[j].l, jump[j].r, jump[j].d, jump[j].u, d + jump[j].t, root);
                }
            } else {
                for (int e = headg[i]; e > 0; e = nextg[e]) {
                    heapAdd(d, tog[e]);
                }
            }
        }
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> w >> h;
    for (int i = 1; i <= n; i++) {
        cin >> x[i] >> y[i];
        arr[i] = i;
    }
    for (int j = 1, p; j <= m; j++) {
        cin >> p;
        cin >> jump[j].t >> jump[j].l >> jump[j].r >> jump[j].d >> jump[j].u;
        addJump(p, j);
    }
    xmin[0] = ymin[0] = INF;
    xmax[0] = ymax[0] = -INF;
    root = build(1, n, 0);
    dijkstra();
    for (int i = 2; i <= n; i++) {
        cout << dist[i] << "\n";
    }
    return 0;
}
#endif