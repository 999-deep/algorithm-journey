// 染色，java版 的 C++17 移植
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
// 1. sum / lcolor / rcolor / change 四个字段名照 java 保留（C++ 里没有同名冲突）。
// 2. main 调迭代版 dfs3 / dfs4；递归版 dfs1 / dfs2 保留作对照。
// 3. query 合并区间时用 rcolor[左] == lcolor[右] 就 ans--，这是本题的核心：
//    两段接起来，若接缝颜色相同，段数要减 1。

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

// 合并信息：左右接缝颜色一样，段数减一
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
		return sum[i];
	}
	down(i);
	int mid = (l + r) / 2;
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

// 单点颜色，只需要一路 down 下去取叶子
int pointColor(int jobi, int l, int r, int i) {
	if (l == r) {
		return lcolor[i];
	}
	down(i);
	int mid = (l + r) / 2;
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

// 逐条重链统计段数，跨链处看上链链头颜色和它父节点的颜色是否相同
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
	stacksize = 0;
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
	dfs3(); // dfs3() 等同于 dfs1(1, 0)，调用迭代版防止爆栈
	dfs4(); // dfs4() 等同于 dfs2(1, 1)，调用迭代版防止爆栈
	build(1, n, 1);
	std::string op;
	int x, y, z;
	for (int i = 1; i <= m; i++) {
		std::cin >> op >> x >> y;
		if (op == "C") {
			std::cin >> z;
			pathUpdate(x, y, z);
		} else {
			std::cout << pathColors(x, y) << "\n";
		}
	}
	return 0;
}
#endif