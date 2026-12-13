// 遥远的国度，java版 的 C++17 移植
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
// 1. min 改名为 minv，避开 std::min。
// 2. main 调迭代版 dfs3 / dfs4；递归版 dfs1 / dfs2 保留作对照。
// 3. 换根后查子树分三种情况（root == u / root 不在 u 的原子树 / root 在 u 的原子树里），
//    第三种要减掉"装着 root 的那个儿子"子树，剩下的两段分别是 [1, dfn[son)-1] 和 [dfn[son)+siz[son), n]。
//    java 版这里没加 dfn[son)-1 >= 1 的判断，但 son 一定是 u 的儿子，dfn[son] >= dfn[u]+1 >= 2，恒成立。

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
// 重置操作的懒更新信息
// 因为题目说了，任何时候节点值一定是正数
// change[i] == 0，表示没有重置懒更新
// change[i] != 0，表示范围内的数字修改为change[i]
int change[MAXN << 2];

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

// 递归版，C++可以通过，java会爆栈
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

// 手写栈，替代递归：fse[i] = {当前节点, 关键值, 边的游标}
int fse[MAXN][3];

int stacksize, first, second, edge;

void push(int fir, int sec, int edg) {
	fse[stacksize][0] = fir;
	fse[stacksize][1] = sec;
	fse[stacksize][2] = edg;
	stacksize++;
}

void pop() {
	--stacksize;
	first = fse[stacksize][0];
	second = fse[stacksize][1];
	edge = fse[stacksize][2];
}

// dfs1的迭代版
void dfs3() {
	stacksize = 0;
	push(1, 0, -1);
	while (stacksize > 0) {
		pop();
		if (edge == -1) {
			fa[first] = second;
			dep[first] = dep[second] + 1;
			siz[first] = 1;
			edge = head[first];
		} else {
			edge = nxt[edge];
		}
		if (edge != 0) {
			push(first, second, edge);
			if (to[edge] != second) {
				push(to[edge], first, -1);
			}
		} else {
			for (int e = head[first], v; e > 0; e = nxt[e]) {
				v = to[e];
				if (v != second) {
					siz[first] += siz[v];
					if (son[first] == 0 || siz[son[first]] < siz[v]) {
						son[first] = v;
					}
				}
			}
		}
	}
}

// dfs2的迭代版
void dfs4() {
	stacksize = 0;
	push(1, 1, -1);
	while (stacksize > 0) {
		pop();
		if (edge == -1) { // edge == -1，表示第一次来到当前节点，并且先处理重儿子
			top[first] = second;
			dfn[first] = ++cntd;
			seg[cntd] = first;
			if (son[first] == 0) {
				continue;
			}
			push(first, second, -2);
			push(son[first], second, -1);
			continue;
		} else if (edge == -2) { // edge == -2，表示处理完当前节点的重儿子，回到了当前节点
			edge = head[first];
		} else { // edge >= 0, 继续处理其他的边
			edge = nxt[edge];
		}
		if (edge != 0) {
			push(first, second, edge);
			if (to[edge] != fa[first] && to[edge] != son[first]) {
				push(to[edge], to[edge], -1);
			}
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
		int mid = (l + r) / 2;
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
		int mid = (l + r) / 2;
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
	int mid = (l + r) / 2;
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

// 已知root一定在u的子树上
// 找到u哪个儿子的子树里有root，返回那个儿子的编号
int findSon(int root, int u) {
	while (top[root] != top[u]) {
		if (fa[top[root]] == u) {
			return top[root];
		}
		root = fa[top[root]];
	}
	return son[u];
}

// 假设树的头节点变成root，在当前树的状态下，查询u的子树中的最小值
int treeQuery(int root, int u) {
	if (root == u) {
		return minv[1];
	} else if (dfn[root] < dfn[u] || dfn[u] + siz[u] <= dfn[root]) {
		return query(dfn[u], dfn[u] + siz[u] - 1, 1, n, 1);
	} else {
		int uson = findSon(root, u);
		int ans = query(1, dfn[uson] - 1, 1, n, 1);
		if (dfn[uson] + siz[uson] <= n) {
			ans = std::min(ans, query(dfn[uson] + siz[uson], n, 1, n, 1));
		}
		return ans;
	}
}

void init() {
	cntg = 0;
	cntd = 0;
	stacksize = 0;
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
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	dfs3(); // dfs3() 等同于 dfs1(1, 0)，调用迭代版防止爆栈
	dfs4(); // dfs4() 等同于 dfs2(1, 1)，调用迭代版防止爆栈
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