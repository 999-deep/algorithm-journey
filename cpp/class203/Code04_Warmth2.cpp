// ============================================================
// 第 203 集【挺难】LCT专题3-LCT维护边权、生成树的题目  ·  Code04_Warmth2
// 题目：温暖会指引我们前行（洛谷 P6664 / UOJ 274）
//   道路有温度和长度两种权值，温度互不相同；x→y 的「最佳路径」是把路径上的道路按温度
//   升序排成序列后字典序最大的那条。操作：find 加边、move 查最佳路径长度和、change 改长度。
// 题目链接：https://www.luogu.com.cn/problem/P6664
// 原文件  ：src/class203/Code04_Warmth2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Warmth2.cpp -o Code04_Warmth2
// 说明    ：由原 java 版逐句转写；LCT 的 splay 部分与原代码一一对应，未做任何改写。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 400001;
const int INF = 1000000001;
int n, m;

int ex[MAXN];
int ey[MAXN];
int et[MAXN];
int el[MAXN];

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
bool rev[MAXN];
int sta[MAXN];

int sum[MAXN];

int mintEdge[MAXN];

void up(int x) {
   int e = x <= n ? 0 : x - n;
   sum[x] = sum[ls[x]] + sum[rs[x]] + el[e];
   mintEdge[x] = e;
   if (et[mintEdge[ls[x]]] < et[mintEdge[x]]) {
       mintEdge[x] = mintEdge[ls[x]];
   }
   if (et[mintEdge[rs[x]]] < et[mintEdge[x]]) {
       mintEdge[x] = mintEdge[rs[x]];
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

void addEdge(int e) {
   int x = ex[e];
   int y = ey[e];
   makeroot(x);
   if (findroot(y) != x) {
       link(x, n + e);
       link(y, n + e);
   } else {
       split(x, y);
       int p = mintEdge[y];
       if (et[e] > et[p]) {
           cut(ex[p], n + p);
           cut(ey[p], n + p);
           link(x, n + e);
           link(y, n + e);
       }
   }
}

void change(int e, int l) {
   splay(n + e);
   el[e] = l;
   up(n + e);
}

int query(int x, int y) {
   makeroot(x);
   if (findroot(y) != x) {
       return -1;
   }
   split(x, y);
   return sum[y];
}

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   cin >> n >> m;
   et[0] = INF;
   string op;
   int e, x, y, t, l;
   for (int i = 1; i <= m; i++) {
       cin >> op;
       if (op == "find") {
           cin >> e >> x >> y >> t >> l;
           e++;
           x++;
           y++;
           ex[e] = x;
           ey[e] = y;
           et[e] = t;
           el[e] = l;
           addEdge(e);
       } else if (op == "move") {
           cin >> x >> y;
           x++;
           y++;
           cout << query(x, y) << "\n";
       } else {
           cin >> e >> l;
           e++;
           change(e, l);
       }
   }
   return 0;
}
