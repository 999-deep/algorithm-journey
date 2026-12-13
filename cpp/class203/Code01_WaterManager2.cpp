// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code01_WaterManager2
// 题目：水管局长（洛谷 P4172）
//   n 个点 m 条无向边，q 次操作：1 x y 查询 x→y 所有路径中「最大边权的最小值」，
//   2 x y 删除 x、y 之间的直接边；任意时刻图连通、无重边无自环。
// 题目链接：https://www.luogu.com.cn/problem/P4172
// 原文件  ：src/class203/Code01_WaterManager2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_WaterManager2.cpp -o Code01_WaterManager2
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

struct Edge {
   int x, y, w;
};

bool EdgeCmp(Edge a, Edge b) {
   return a.w < b.w;
}

const int MAXN = 200001;
int n, m, q;
Edge arr[MAXN];

int qop[MAXN];
int qx[MAXN];
int qy[MAXN];

int father[MAXN];

bool deleted[MAXN];
map<pair<int, int>, int> edgeMap;

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
bool rev[MAXN];
int sta[MAXN];

int maxEdge[MAXN];
int ans[MAXN];

int find(int x) {
   if (x != father[x]) {
       father[x] = find(father[x]);
   }
   return father[x];
}

void up(int x) {
   maxEdge[x] = x <= n ? 0 : x - n;
   if (arr[maxEdge[ls[x]]].w > arr[maxEdge[x]].w) {
       maxEdge[x] = maxEdge[ls[x]];
   }
   if (arr[maxEdge[rs[x]]].w > arr[maxEdge[x]].w) {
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

pair<int, int> key(int x, int y) {
   int a = min(x, y);
   int b = max(x, y);
   return {a, b};
}

void prepare() {
   for (int i = 1; i <= n; i++) {
       father[i] = i;
   }
   sort(arr + 1, arr + m + 1, EdgeCmp);
   for (int i = 1; i <= m; i++) {
       edgeMap[key(arr[i].x, arr[i].y)] = i;
   }
   for (int i = 1; i <= q; i++) {
       if (qop[i] == 2) {
           deleted[edgeMap[key(qx[i], qy[i])]] = true;
       }
   }
   int edgeCnt = 0;
   for (int i = 1; i <= m && edgeCnt != n - 1; i++) {
       if (!deleted[i]) {
           int x = arr[i].x, y = arr[i].y, fx = find(x), fy = find(y);
           if (fx != fy) {
               father[fx] = fy;
               link(x, n + i);
               link(y, n + i);
               edgeCnt++;
           }
       }
   }
}

void addEdge(int e) {
   split(arr[e].x, arr[e].y);
   int maxe = maxEdge[arr[e].y];
   if (arr[e].w < arr[maxe].w) {
       cut(arr[maxe].x, n + maxe);
       cut(arr[maxe].y, n + maxe);
       link(arr[e].x, n + e);
       link(arr[e].y, n + e);
   }
}

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   cin >> n >> m >> q;
   for (int i = 1; i <= m; i++) {
       cin >> arr[i].x >> arr[i].y >> arr[i].w;
   }
   for (int i = 1; i <= q; i++) {
       cin >> qop[i] >> qx[i] >> qy[i];
   }
   prepare();
   for (int i = q; i >= 1; i--) {
       if (qop[i] == 1) {
           split(qx[i], qy[i]);
           ans[i] = arr[maxEdge[qy[i]]].w;
       } else {
           addEdge(edgeMap[key(qx[i], qy[i])]);
       }
   }
   for (int i = 1; i <= q; i++) {
       if (qop[i] == 1) {
           cout << ans[i] << "\n";
       }
   }
   return 0;
}
