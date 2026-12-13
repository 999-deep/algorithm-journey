// 染色，C++版（原 java 文件里被注释掉的那份 C++ 实现，放开 + 整理）
// 一共有n个节点，给定n-1条边，节点连成一棵树，每个节点给定初始颜色值
// 连续相同颜色被认为是一段，变化了就认为是另一段
// 比如，112221，有三个颜色段，分别为 11、222、1
// 一共有m条操作，每种操作是如下2种类型中的一种
// 操作 C x y z : x到y的路径上，每个节点的颜色都改为z
// 操作 Q x y   : x到y的路径上，打印有几个颜色段
// 1 <= n、m <= 10^5
// 1 <= 任何时候的颜色值 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P2486
//
// 移植说明：
// 1. 递归 dfs 版；1e5 的链要加 -Wl,--stack,268435456。
// 2. next -> nxt，避开 std::next；sum/lcolor/rcolor/change 保持原名。

#include <iostream>
#include <cstring>
#include <string>
#include <algorithm>

const int MAXN = 100001;

int n, m;
int arr[MAXN];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

int fa[MAXN];
int dep[MAXN];
int siz[MAXN];
int son[MAXN];
int top[MAXN];
int dfn[MAXN];
int seg[MAXN];
int cntd = 0;

int sum[MAXN << 2];
int lcolor[MAXN << 2];
int rcolor[MAXN << 2];
int change[MAXN << 2];

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int f) {
	fa[u] = f;
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			siz[u] += siz[v];
			if (son[u] == 0 || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}
}

void dfs2(int u, int t) {
	top[u] = t;
	dfn[u] = ++cntd;
	seg[cntd] = u;
	if (son[u] == 0) {
		return;
	}
	dfs2(son[u], t);
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, v);
		}
	}
}

void up(int i) {
	sum[i] = sum[i << 1] + sum[i << 1 | 1];
	if (rcolor[i << 1] == lcolor[i << 1 | 1]) {
		sum[i]--;
	}
	lcolor[i] = lcolor[i << 1];
	rcolor[i] = rcolor[i << 1 | 1];
}

void lazy(int i, int v) {
	sum[i] = 1;
	lcolor[i] = v;
	rcolor[i] = v;
	change[i] = v;
}

void down(int i) {
	if (change[i] != 0) {
		lazy(i << 1, change[i]);
		lazy(i << 1 | 1, change[i]);
		change[i] = 0;
	}
}

void build(int l, int r, int i) {
	if (l == r) {
		sum[i] = 1;
		lcolor[i] = arr[seg[l]];
		rcolor[i] = arr[seg[l]];
	} else {
		int mid = (l + r) >> 1;
		build(l, mid, i << 1);
		build(mid + 1, r, i << 1 | 1);
		up(i);
	}
}

void update(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		lazy(i, jobv);
	} else {
		down(i);
		int mid = (l + r) >> 1;
		if (jobl <= mid) {
			update(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

int query(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return sum[i];
	}
	down(i);
	int mid = (l + r) >> 1;
	if (jobr <= mid) {
		return query(jobl, jobr, l, mid, i << 1);
	} else if (jobl > mid) {
		return query(jobl, jobr, mid + 1, r, i << 1 | 1);
	} else {
		int ans = query(jobl, jobr, l, mid, i << 1) + query(jobl, jobr, mid + 1, r, i << 1 | 1);
		if (rcolor[i << 1] == lcolor[i << 1 | 1]) {
			ans--;
		}
		return ans;
	}
}

int pointColor(int jobi, int l, int r, int i) {
	if (l == r) {
		return lcolor[i];
	}
	down(i);
	int mid = (l + r) >> 1;
	if (jobi <= mid) {
		return pointColor(jobi, l, mid, i << 1);
	} else {
		return pointColor(jobi, mid + 1, r, i << 1 | 1);
	}
}

void pathUpdate(int x, int y, int v) {
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			update(dfn[top[y]], dfn[y], v, 1, n, 1);
			y = fa[top[y]];
		} else {
			update(dfn[top[x]], dfn[x], v, 1, n, 1);
			x = fa[top[x]];
		}
	}
	update(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), v, 1, n, 1);
}

int pathColors(int x, int y) {
	int ans = 0, sonc, fac;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans += query(dfn[top[y]], dfn[y], 1, n, 1);
			sonc = pointColor(dfn[top[y]], 1, n, 1);
			fac = pointColor(dfn[fa[top[y]]], 1, n, 1);
			y = fa[top[y]];
		} else {
			ans += query(dfn[top[x]], dfn[x], 1, n, 1);
			sonc = pointColor(dfn[top[x]], 1, n, 1);
			fac = pointColor(dfn[fa[top[x]]], 1, n, 1);
			x = fa[top[x]];
		}
		if (sonc == fac) {
			ans--;
		}
	}
	ans += query(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), 1, n, 1);
	return ans;
}

void init() {
	cntg = 0;
	cntd = 0;
	memset(head, 0, sizeof(head));
	memset(fa, 0, sizeof(fa));
	memset(dep, 0, sizeof(dep));
	memset(siz, 0, sizeof(siz));
	memset(son, 0, sizeof(son));
	memset(top, 0, sizeof(top));
	memset(dfn, 0, sizeof(dfn));
	memset(seg, 0, sizeof(seg));
	memset(sum, 0, sizeof(sum));
	memset(lcolor, 0, sizeof(lcolor));
	memset(rcolor, 0, sizeof(rcolor));
	memset(change, 0, sizeof(change));
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs1(1, 0);
	dfs2(1, 1);
	build(1, n, 1);
	std::string op;
	int x, y, z;
	while (m--) {
		std::cin >> op >> x >> y;
		if (op == "C") {
			std::cin >> z;
			pathUpdate(x, y, z);
		} else {
			std::cout << pathColors(x, y) << '\n';
		}
	}
	return 0;
}
#endif