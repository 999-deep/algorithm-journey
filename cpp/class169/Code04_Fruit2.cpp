// 接水果，C++版
// 一共有n个点，给定n-1条无向边，所有点连成一棵树
// 一共有p个盘子，每个盘子格式 a b c : 盘子是点a到点b的路径，盘子权值为c
// 一共有q个水果，每个水果格式 u v k : 水果是点u到点v的路径，k含义如下
// 如果一个盘子路径完全在一个水果路径的内部，那么该盘子可以接住该水果
// 那么对于每个水果，可能有很多盘子都可以将其接住，打印其中第k小的权值
// 1 <= n、p、q <= 4 * 10^4
// 0 <= 盘子权值 <= 10^9
// 内存可用空间500MB
// 测试链接 : https://www.luogu.com.cn/problem/P3242
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
//
// 本文件是把 Java 文件里被注释掉的 C++ 段放开、再按规范整理后的写法：
// 1）event 用结构体 Event（op, x, yl, yr, v, y, k, i），排序用 std::sort + EventCmp
//    （Java 版那份是 int[][8] + qsort，见 Code04_Fruit1.cpp）
// 2）next 改名为 nxt；dfs 直接递归（本机跑 n = 4e4 的链要加 -Wl,--stack,268435456）

#include <iostream>
#include <algorithm>
#include <cstring>

struct Event {
	int op, x, yl, yr, v, y, k, i;
};

bool EventCmp(Event e1, Event e2) {
	if (e1.x != e2.x) {
		return e1.x < e2.x;
	}
	return e1.op < e2.op;
}

const int MAXN = 40001;

const int MAXP = 16;

const int INF = 1000000001;

int n, p, q;

int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

int cntg = 0;

int dep[MAXN];

int ldfn[MAXN];

int rdfn[MAXN];

int stjump[MAXN][MAXP];

int cntd = 0;

int tree[MAXN];

int eid[MAXN << 3];

Event event[MAXN << 3];

int cnte = 0;

int lset[MAXN << 3];

int rset[MAXN << 3];

int ans[MAXN];

void init() {
	cntg = 0;
	cntd = 0;
	cnte = 0;
	std::memset(head, 0, sizeof(head));
	std::memset(tree, 0, sizeof(tree));
	std::memset(ans, 0, sizeof(ans));
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1;
	ldfn[u] = ++cntd;
	stjump[u][0] = fa;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		if (to[e] != fa) {
			dfs(to[e], u);
		}
	}
	rdfn[u] = cntd;
}

int lca(int a, int b) {
	if (dep[a] < dep[b]) {
		int tmp = a;
		a = b;
		b = tmp;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (dep[stjump[a][p]] >= dep[b]) {
			a = stjump[a][p];
		}
	}
	if (a == b) {
		return a;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (stjump[a][p] != stjump[b][p]) {
			a = stjump[a][p];
			b = stjump[b][p];
		}
	}
	return stjump[a][0];
}

int lcaSon(int a, int b) {
	if (dep[a] < dep[b]) {
		int tmp = a;
		a = b;
		b = tmp;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (dep[stjump[a][p]] > dep[b]) {
			a = stjump[a][p];
		}
	}
	return a;
}

int lowbit(int i) {
	return i & -i;
}

void add(int i, int v) {
	while (i <= n) {
		tree[i] += v;
		i += lowbit(i);
	}
}

void add(int l, int r, int v) {
	add(l, v);
	add(r + 1, -v);
}

int query(int i) {
	int ret = 0;
	while (i > 0) {
		ret += tree[i];
		i -= lowbit(i);
	}
	return ret;
}

void addPlate(int x, int yl, int yr, int v) {
	event[++cnte].op = 1;
	event[cnte].x = x;
	event[cnte].yl = yl;
	event[cnte].yr = yr;
	event[cnte].v = v;
}

void delPlate(int x, int yl, int yr, int v) {
	event[++cnte].op = 2;
	event[cnte].x = x;
	event[cnte].yl = yl;
	event[cnte].yr = yr;
	event[cnte].v = v;
}

void addFruit(int x, int y, int k, int i) {
	event[++cnte].op = 3;
	event[cnte].x = x;
	event[cnte].y = y;
	event[cnte].k = k;
	event[cnte].i = i;
}

void compute(int el, int er, int vl, int vr) {
	if (el > er) {
		return;
	}
	if (vl == vr) {
		for (int i = el; i <= er; i++) {
			int id = eid[i];
			if (event[id].op == 3) {
				ans[event[id].i] = vl;
			}
		}
	} else {
		int mid = (vl + vr) >> 1;
		int lsiz = 0, rsiz = 0;
		for (int i = el; i <= er; i++) {
			int id = eid[i];
			if (event[id].op == 1) {
				if (event[id].v <= mid) {
					add(event[id].yl, event[id].yr, 1);
					lset[++lsiz] = id;
				} else {
					rset[++rsiz] = id;
				}
			} else if (event[id].op == 2) {
				if (event[id].v <= mid) {
					add(event[id].yl, event[id].yr, -1);
					lset[++lsiz] = id;
				} else {
					rset[++rsiz] = id;
				}
			} else {
				int satisfy = query(event[id].y);
				if (satisfy >= event[id].k) {
					lset[++lsiz] = id;
				} else {
					event[id].k -= satisfy;
					rset[++rsiz] = id;
				}
			}
		}
		// 任何盘子都有两条扫描线，一加一减，同一盘子的两条线一定一起走到同一侧，
		// 所以循环结束时树状数组自然清空，不需要撤销
		for (int i = 1; i <= lsiz; i++) {
			eid[el + i - 1] = lset[i];
		}
		for (int i = 1; i <= rsiz; i++) {
			eid[el + lsiz + i - 1] = rset[i];
		}
		compute(el, el + lsiz - 1, vl, mid);
		compute(el + lsiz, er, mid + 1, vr);
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> p >> q;
	init();
	for (int i = 1, a, b; i < n; i++) {
		std::cin >> a >> b;
		addEdge(a, b);
		addEdge(b, a);
	}
	dfs(1, 0);
	for (int i = 1, a, b, c; i <= p; i++) {
		std::cin >> a >> b >> c;
		if (ldfn[a] > ldfn[b]) {
			int tmp = a;
			a = b;
			b = tmp;
		}
		int ablca = lca(a, b);
		if (ablca == a || ablca == b) {
			int son = lcaSon(a, b);
			addPlate(1, ldfn[b], rdfn[b], c);
			delPlate(ldfn[son], ldfn[b], rdfn[b], c);
			addPlate(ldfn[b], rdfn[son] + 1, n, c);
			delPlate(rdfn[b] + 1, rdfn[son] + 1, n, c);
		} else {
			addPlate(ldfn[a], ldfn[b], rdfn[b], c);
			delPlate(rdfn[a] + 1, ldfn[b], rdfn[b], c);
		}
	}
	for (int i = 1, a, b, k; i <= q; i++) {
		std::cin >> a >> b >> k;
		addFruit(std::min(ldfn[a], ldfn[b]), std::max(ldfn[a], ldfn[b]), k, i);
	}
	std::sort(event + 1, event + cnte + 1, EventCmp);
	for (int i = 1; i <= cnte; i++) {
		eid[i] = i;
	}
	compute(1, cnte, 0, INF);
	for (int i = 1; i <= q; i++) {
		std::cout << ans[i] << '\n';
	}
	return 0;
}

#endif