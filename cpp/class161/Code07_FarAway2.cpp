// 遥远的国度，C++版（原 java 文件里被注释掉的那份 C++ 实现，放开 + 整理）
// 一共有n个节点，给定n-1条边，节点连成一棵树，给定树的初始头节点，给定每个点的点权
// 一共有m条操作，每种操作是如下3种类型中的一种
// 操作 1 x     : 树的头节点变成x，整棵树需要重新组织
// 操作 2 x y v : x到y的路径上，所有节点的值改成v
// 操作 3 x     : 在当前树的状态下，打印x的子树中的最小值
// 1 <= n、m <= 10^5
// 任何时候节点值一定是正数
// 测试链接 : https://www.luogu.com.cn/problem/P3979
//
// 移植说明：
// 1. 递归 dfs 版；min 改名 minv，避开 std::min。
// 2. 与 java 版唯一的差别：这里多了一句 `if (1 <= dfn[uson] - 1)` 的保护。
//    实际不会触发（uson 必是 u 的儿子，dfn[uson] >= 2），纯粹是防御性写法，行为不变。

#include <iostream>
#include <cstring>
#include <algorithm>
#include <climits>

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

int minv[MAXN << 2];
int change[MAXN << 2];

void addEdge(int u, int v) {
	++cntg;
	nxt[cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int f) {
	fa[u] = f;
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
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
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, v);
		}
	}
}

void up(int i) {
	minv[i] = std::min(minv[i << 1], minv[i << 1 | 1]);
}

void lazy(int i, int v) {
	minv[i] = v;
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
		minv[i] = arr[seg[l]];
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
		return minv[i];
	}
	down(i);
	int mid = (l + r) >> 1;
	int ans = INT_MAX;
	if (jobl <= mid) {
		ans = std::min(ans, query(jobl, jobr, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::min(ans, query(jobl, jobr, mid + 1, r, i << 1 | 1));
	}
	return ans;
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

int findSon(int root, int u) {
	while (top[root] != top[u]) {
		if (fa[top[root]] == u) {
			return top[root];
		}
		root = fa[top[root]];
	}
	return son[u];
}

int treeQuery(int root, int u) {
	if (root == u) {
		return minv[1];
	} else if (dfn[root] < dfn[u] || dfn[u] + siz[u] <= dfn[root]) {
		return query(dfn[u], dfn[u] + siz[u] - 1, 1, n, 1);
	} else {
		int uson = findSon(root, u);
		int ans = INT_MAX;
		if (1 <= dfn[uson] - 1) {
			ans = std::min(ans, query(1, dfn[uson] - 1, 1, n, 1));
		}
		if (dfn[uson] + siz[uson] <= n) {
			ans = std::min(ans, query(dfn[uson] + siz[uson], n, 1, n, 1));
		}
		return ans;
	}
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
	memset(minv, 0, sizeof(minv));
	memset(change, 0, sizeof(change));
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n >> m;
	for (int i = 1; i < n; i++) {
		int u, v;
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	dfs1(1, 0);
	dfs2(1, 1);
	build(1, n, 1);
	int root;
	std::cin >> root;
	for (int i = 1, op, x, y, v; i <= m; i++) {
		std::cin >> op;
		if (op == 1) {
			std::cin >> root;
		} else if (op == 2) {
			std::cin >> x >> y >> v;
			pathUpdate(x, y, v);
		} else {
			std::cin >> x;
			std::cout << treeQuery(root, x) << "\n";
		}
	}
	return 0;
}
#endif