// 网络，java版
// 一共有n个服务器，给定n-1条边，所有服务器连成一棵树
// 某两个服务器之间的路径上，可能接受一条请求，路径上的所有服务器都需要保存该请求的重要度
// 一共有m条操作，每条操作是如下3种类型中的一种，操作依次发生，第i条操作发生的时间为i
// 操作 0 x y v : x号服务器到y号服务器的路径上，增加了一个重要度为v的请求
// 操作 1 t     : 当初时间为t的操作，一定是增加请求的操作，现在这个请求结束了
// 操作 2 x     : 当前时间下，和x号服务器无关的所有请求中，打印最大的重要度
// 关于操作2，如果当前时间下，没有任何请求、或者所有请求都和x号服务器有关，打印-1
// 2 <= n <= 10^5    1 <= m <= 2 * 10^5    1 <= 重要度 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3250
//
// C++ 移植说明：
// 1）链式前向星的 next 与 std::next 同名，按规范改名为 nxt，含义不变
// 2）dfs1（递归版）在 Java 里会爆栈，所以 Java 版 main 调的是迭代版 dfs2；本文件完全照抄这个选择，
//    同时保留递归版 dfs1 作对照
// 3）清空动作（head、tree、cntg、cntd、cntq）集中在 init()，main / tests 显式调用

#include <iostream>
#include <cstring>

const int MAXN = 100001;

const int MAXM = 200001;

const int MAXP = 20;

const int INF = 1000000001;

int n, m;

// 链式前向星
int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

int cntg = 0;

// 树上点差分 + 树上倍增
int fa[MAXN];

int dep[MAXN];

int siz[MAXN];

int dfn[MAXN];

int stjump[MAXN][MAXP];

int cntd = 0;

// 树状数组
int tree[MAXN];

// 事件编号组成的数组
int eid[MAXM];

// 如果op == 0，添加点x到点y，重要度为v的路径
// 如果op == 1，删除点x到点y，重要度为v的路径
// 如果op == 2，查询和x相关的答案，y表示问题的编号
int op[MAXM];

int x[MAXM];

int y[MAXM];

int v[MAXM];

int cntq = 0;

// 整体二分
int lset[MAXM];

int rset[MAXM];

int ans[MAXM];

void init() {
	cntg = 0;
	cntd = 0;
	cntq = 0;
	std::memset(head, 0, sizeof(head));
	std::memset(tree, 0, sizeof(tree));
	std::memset(ans, 0, sizeof(ans));
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

// 递归版，C++可以通过，java会爆栈
void dfs1(int u, int f) {
	fa[u] = f;
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	dfn[u] = ++cntd;
	stjump[u][0] = f;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int e = head[u]; e != 0; e = nxt[e]) {
		if (to[e] != f) {
			dfs1(to[e], u);
		}
	}
	for (int e = head[u]; e != 0; e = nxt[e]) {
		if (to[e] != f) {
			siz[u] += siz[to[e]];
		}
	}
}

// 不会改迭代版，去看讲解118，详解了从递归版改迭代版
int ufe[MAXN][3];

int stacksize, u, f, e;

void push(int u, int f, int e) {
	ufe[stacksize][0] = u;
	ufe[stacksize][1] = f;
	ufe[stacksize][2] = e;
	stacksize++;
}

void pop() {
	--stacksize;
	u = ufe[stacksize][0];
	f = ufe[stacksize][1];
	e = ufe[stacksize][2];
}

// dfs1的迭代版
void dfs2() {
	stacksize = 0;
	push(1, 0, -1);
	while (stacksize > 0) {
		pop();
		if (e == -1) {
			fa[u] = f;
			dep[u] = dep[f] + 1;
			siz[u] = 1;
			dfn[u] = ++cntd;
			stjump[u][0] = f;
			for (int p = 1; p < MAXP; p++) {
				stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
			}
			e = head[u];
		} else {
			e = nxt[e];
		}
		if (e != 0) {
			push(u, f, e);
			if (to[e] != f) {
				push(to[e], u, -1);
			}
		} else {
			for (int e2 = head[u]; e2 != 0; e2 = nxt[e2]) {
				if (to[e2] != f) {
					siz[u] += siz[to[e2]];
				}
			}
		}
	}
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

int lowbit(int i) {
	return i & -i;
}

void add(int i, int v) {
	while (i <= n) {
		tree[i] += v;
		i += lowbit(i);
	}
}

int query(int i) {
	int ret = 0;
	while (i > 0) {
		ret += tree[i];
		i -= lowbit(i);
	}
	return ret;
}

// 点x到点y的路径上，每个点增加v个请求数量
void pathAdd(int x, int y, int v) {
	int xylca = lca(x, y);
	int lcafa = fa[xylca];
	add(dfn[x], v);
	add(dfn[y], v);
	add(dfn[xylca], -v);
	if (lcafa != 0) {
		add(dfn[lcafa], -v);
	}
}

// 查询和x点相关的请求数量
int pointQuery(int x) {
	return query(dfn[x] + siz[x] - 1) - query(dfn[x] - 1);
}

void compute(int el, int er, int vl, int vr) {
	if (el > er) {
		return;
	}
	if (vl == vr) {
		for (int i = el; i <= er; i++) {
			int id = eid[i];
			if (op[id] == 2) {
				ans[y[id]] = vl;
			}
		}
	} else {
		int mid = (vl + vr) / 2;
		int lsiz = 0, rsiz = 0, request = 0;
		for (int i = el; i <= er; i++) {
			int id = eid[i];
			if (op[id] == 0) {
				if (v[id] <= mid) {
					lset[++lsiz] = id;
				} else {
					pathAdd(x[id], y[id], 1);
					request++;
					rset[++rsiz] = id;
				}
			} else if (op[id] == 1) {
				if (v[id] <= mid) {
					lset[++lsiz] = id;
				} else {
					pathAdd(x[id], y[id], -1);
					request--;
					rset[++rsiz] = id;
				}
			} else {
				if (pointQuery(x[id]) == request) {
					lset[++lsiz] = id;
				} else {
					rset[++rsiz] = id;
				}
			}
		}
		for (int i = 1; i <= lsiz; i++) {
			eid[el + i - 1] = lset[i];
		}
		for (int i = 1; i <= rsiz; i++) {
			eid[el + lsiz + i - 1] = rset[i];
		}
		for (int i = 1; i <= rsiz; i++) {
			int id = rset[i];
			if (op[id] == 0 && v[id] > mid) {
				pathAdd(x[id], y[id], -1);
			}
			if (op[id] == 1 && v[id] > mid) {
				pathAdd(x[id], y[id], 1);
			}
		}
		compute(el, el + lsiz - 1, vl, mid);
		compute(el + lsiz, er, mid + 1, vr);
	}
}

void prepare() {
	dfs2();
	for (int i = 1; i <= m; i++) {
		if (op[i] == 1) {
			int pre = x[i];
			x[i] = x[pre];
			y[i] = y[pre];
			v[i] = v[pre];
		}
		if (op[i] == 2) {
			y[i] = ++cntq;
		}
	}
	for (int i = 1; i <= m; i++) {
		eid[i] = i;
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	init();
	for (int i = 1, a, b; i < n; i++) {
		std::cin >> a >> b;
		addEdge(a, b);
		addEdge(b, a);
	}
	for (int i = 1; i <= m; i++) {
		std::cin >> op[i] >> x[i];
		if (op[i] == 0) {
			std::cin >> y[i] >> v[i];
		}
	}
	prepare();
	compute(1, m, 0, INF);
	for (int i = 1; i <= cntq; i++) {
		if (ans[i] == 0) {
			std::cout << -1 << '\n';
		} else {
			std::cout << ans[i] << '\n';
		}
	}
	return 0;
}

#endif