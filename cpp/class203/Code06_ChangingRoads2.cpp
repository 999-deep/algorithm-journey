// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code06_ChangingRoads2
// 题目：变化的道路（洛谷 P4319）
//   n 个点先有一棵始终存在的树；另有 m 条只在 [l, r] 天存在的道路，边权是过路费（同一天只收一次）。
//   求每天从 1 号点出发遍历所有点的最小总费用 + 1，天数固定 32766。
// 题目链接：https://www.luogu.com.cn/problem/P4319
// 原文件  ：src/class203/Code06_ChangingRoads2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_ChangingRoads2.cpp -o Code06_ChangingRoads2
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int MAXN = 200001;
const int MAXD = 32767;
const int MAXT = 4000001;
int n, m;

int ex[MAXN];
int ey[MAXN];
int ew[MAXN];
int cnte;

int head[MAXD << 2];
int nxt[MAXT];
int to[MAXT];
int cntg;

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
bool rev[MAXN];
int sta[MAXN];

int maxEdge[MAXN];

int rollbackEdge[MAXN << 1];
int rollbackType[MAXN << 1];
int opsize;

ll mstSum = 1;
ll ans[MAXD];

void rangeAddEdge(int i, int e) {
   nxt[++cntg] = head[i];
   to[cntg] = e;
   head[i] = cntg;
}

void add(int jobl, int jobr, int jobe, int l, int r, int i) {
   if (jobl <= l && r <= jobr) {
       rangeAddEdge(i, jobe);
   } else {
       int mid = (l + r) >> 1;
       if (jobl <= mid) {
           add(jobl, jobr, jobe, l, mid, i << 1);
       }
       if (jobr > mid) {
           add(jobl, jobr, jobe, mid + 1, r, i << 1 | 1);
       }
   }
}

void up(int x) {
   maxEdge[x] = x <= n ? 0 : x - n;
   if (ew[maxEdge[ls[x]]] > ew[maxEdge[x]]) {
       maxEdge[x] = maxEdge[ls[x]];
   }
   if (ew[maxEdge[rs[x]]] > ew[maxEdge[x]]) {
       maxEdge[x] = maxEdge[rs[x]];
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

void cut(int x, int y) {
   makeroot(x);
   if (findroot(y) == x && fa[y] == x && ls[y] == 0 && rs[x] == y) {
       fa[y] = rs[x] = 0;
       up(x);
   }
}

void backup(int edge, int type) {
   rollbackEdge[++opsize] = edge;
   rollbackType[opsize] = type;
}

void addEdge(int e) {
   int x = ex[e];
   int y = ey[e];
   makeroot(x);
   if (findroot(y) != x) {
       link(x, n + e);
       link(y, n + e);
       backup(e, 1);
       mstSum += ew[e];
   } else {
       split(x, y);
       int pre = maxEdge[y];
       if (ew[pre] > ew[e]) {
           cut(ex[pre], n + pre);
           cut(ey[pre], n + pre);
           backup(pre, 2);
           mstSum -= ew[pre];
           link(x, n + e);
           link(y, n + e);
           backup(e, 1);
           mstSum += ew[e];
       }
   }
}

void undo() {
   int e = rollbackEdge[opsize];
   int t = rollbackType[opsize--];
   if (t == 1) {
       cut(ex[e], n + e);
       cut(ey[e], n + e);
       mstSum -= ew[e];
   } else {
       link(ex[e], n + e);
       link(ey[e], n + e);
       mstSum += ew[e];
   }
}

void dfs(int l, int r, int i) {
   int tmp = opsize;
   for (int k = head[i]; k != 0; k = nxt[k]) {
       addEdge(to[k]);
   }
   if (l == r) {
       ans[l] = mstSum;
   } else {
       int mid = (l + r) >> 1;
       dfs(l, mid, i << 1);
       dfs(mid + 1, r, i << 1 | 1);
   }
   while (opsize > tmp) {
       undo();
   }
}

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   cin >> n;
   int day = MAXD - 1;
   for (int i = 1; i < n; i++) {
       cin >> ex[++cnte];
       cin >> ey[cnte];
       cin >> ew[cnte];
       add(1, day, cnte, 1, day, 1);
   }
   cin >> m;
   for (int i = 1, l, r; i <= m; i++) {
       cin >> ex[++cnte];
       cin >> ey[cnte];
       cin >> ew[cnte];
       cin >> l;
       cin >> r;
       add(l, r, cnte, 1, day, 1);
   }
   dfs(1, day, 1);
   for (int i = 1; i <= day; i++) {
       cout << ans[i] << "\n";
   }
   return 0;
}
