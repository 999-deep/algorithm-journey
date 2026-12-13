// 路径最大值与累加和，C++版（原 java 文件里被注释掉的那份 C++ 实现，放开 + 整理）
// 一共有n个节点，给定n-1条边，节点连成一棵树，每个节点给定权值
// 一共有m条操作，每种操作是如下3种类型中的一种
// 操作 CHANGE x y : x的权值修改为y
// 操作 QMAX x y   : x到y的路径上，打印节点值的最大值
// 操作 QSUM x y   : x到y的路径上，打印节点值的累加和
// 1 <= n <= 3 * 10^4
// 0 <= m <= 2 * 10^5
// -30000 <= 节点权值 <= +30000
// 测试链接 : https://www.luogu.com.cn/problem/P2590
//
// 移植说明：
// 1. 这份是递归 dfs 版（原注释里的 C++ 实现），n 只有 3e4，递归深度安全。
// 2. sum -> sumv、max -> maxv，避开 std::max。
// 3. 输入顺序：n、n-1 条边、n 个点权、m、m 条操作。

#include <iostream>
#include <cstring>
#include <string>
#include <algorithm>

const int MAXN = 30001;
const int INF = 10000001;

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

int maxv[MAXN << 2];
int sumv[MAXN << 2];

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int f) {
	fa[u] = f;
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	for (int e = head[u], v; e; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u], v; e; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			siz[u] += siz[v];
			if (!son[u] || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}
}

void dfs2(int u, int t) {
	top[u] = t;
	dfn[u] = ++cntd;
	seg[cntd] = u;
	if (!son[u]) {
		return;
	}
	dfs2(son[u], t);
	for (int e = head[u], v; e; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, v);
		}
	}
}

void up(int i) {
	sumv[i] = sumv[i << 1] + sumv[i << 1 | 1];
	maxv[i] = std::max(maxv[i << 1], maxv[i << 1 | 1]);
}

void build(int l, int r, int i) {
	if (l == r) {
		sumv[i] = maxv[i] = arr[seg[l]];
	} else {
		int mid = (l + r) / 2;
		build(l, mid, i << 1);
		build(mid + 1, r, i << 1 | 1);
		up(i);
	}
}

void update(int jobi, int jobv, int l, int r, int i) {
	if (l == r) {
		sumv[i] = maxv[i] = jobv;
	} else {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			update(jobi, jobv, l, mid, i << 1);
		} else {
			update(jobi, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

int queryMax(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return maxv[i];
	}
	int mid = (l + r) / 2, ans = -INF;
	if (jobl <= mid) {
		ans = std::max(ans, queryMax(jobl, jobr, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
	}
	return ans;
}

int querySum(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return sumv[i];
	}
	int mid = (l + r) / 2, ans = 0;
	if (jobl <= mid) {
		ans += querySum(jobl, jobr, l, mid, i << 1);
	}
	if (jobr > mid) {
		ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
	}
	return ans;
}

void pointUpdate(int u, int v) {
	update(dfn[u], v, 1, n, 1);
}

int pathMax(int x, int y) {
	int ans = -INF;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans = std::max(ans, queryMax(dfn[top[y]], dfn[y], 1, n, 1));
			y = fa[top[y]];
		} else {
			ans = std::max(ans, queryMax(dfn[top[x]], dfn[x], 1, n, 1));
			x = fa[top[x]];
		}
	}
	return std::max(ans, queryMax(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), 1, n, 1));
}

int pathSum(int x, int y) {
	int ans = 0;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans += querySum(dfn[top[y]], dfn[y], 1, n, 1);
			y = fa[top[y]];
		} else {
			ans += querySum(dfn[top[x]], dfn[x], 1, n, 1);
			x = fa[top[x]];
		}
	}
	return ans + querySum(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), 1, n, 1);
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
	memset(maxv, 0, sizeof(maxv));
	memset(sumv, 0, sizeof(sumv));
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n;
	for (int i = 1, u, v; i < n; i++) {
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
	std::cin >> m;
	std::string op;
	int x, y;
	while (m--) {
		std::cin >> op >> x >> y;
		if (op == "CHANGE") {
			pointUpdate(x, y);
		} else if (op == "QMAX") {
			std::cout << pathMax(x, y) << '\n';
		} else {
			std::cout << pathSum(x, y) << '\n';
		}
	}
	return 0;
}
#endif