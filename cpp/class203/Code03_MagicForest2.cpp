// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code03_MagicForest2
// 题目：魔法森林（洛谷 P2387）
//   每条边有两种权 a、b，路径代价 = 路径上最大 a + 路径上最大 b，
//   求 1 号点到 n 号点的最小代价，不可达输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/P2387
// 原文件  ：src/class203/Code03_MagicForest2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MagicForest2.cpp -o Code03_MagicForest2
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

struct Edge {
   int x, y, a, b;
};

bool EdgeCmp(Edge e1, Edge e2) {
   return e1.a < e2.a;
}

const int MAXN = 200001;
const int INF = 1000000001;
int n, m;
Edge arr[MAXN];

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
bool rev[MAXN];
int sta[MAXN];

int maxaEdge[MAXN];
int maxbEdge[MAXN];

void up(int x) {
   maxaEdge[x] = x <= n ? 0 : x - n;
   if (arr[maxaEdge[ls[x]]].a > arr[maxaEdge[x]].a) {
       maxaEdge[x] = maxaEdge[ls[x]];
   }
   if (arr[maxaEdge[rs[x]]].a > arr[maxaEdge[x]].a) {
       maxaEdge[x] = maxaEdge[rs[x]];
   }
   maxbEdge[x] = x <= n ? 0 : x - n;
   if (arr[maxbEdge[ls[x]]].b > arr[maxbEdge[x]].b) {
       maxbEdge[x] = maxbEdge[ls[x]];
   }
   if (arr[maxbEdge[rs[x]]].b > arr[maxbEdge[x]].b) {
       maxbEdge[x] = maxbEdge[rs[x]];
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

int compute() {
   sort(arr + 1, arr + m + 1, EdgeCmp);
   int ans = INF;
   for (int i = 1; i <= m; i++) {
       int x = arr[i].x;
       int y = arr[i].y;
       if (x != y) {
           makeroot(x);
           if (findroot(y) != x) {
               link(x, n + i);
               link(y, n + i);
           } else {
               split(x, y);
               int pre = maxbEdge[y];
               if (arr[i].b < arr[pre].b) {
                   cut(arr[pre].x, n + pre);
                   cut(arr[pre].y, n + pre);
                   link(x, n + i);
                   link(y, n + i);
               }
           }
       }
       makeroot(1);
       if (findroot(n) == 1) {
           split(1, n);
           ans = min(ans, arr[maxaEdge[n]].a + arr[maxbEdge[n]].b);
       }
   }
   return ans == INF ? -1 : ans;
}

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   cin >> n >> m;
   for (int i = 1; i <= m; i++) {
       cin >> arr[i].x >> arr[i].y >> arr[i].a >> arr[i].b;
   }
   int ans = compute();
   cout << ans << "\n";
   return 0;
}
