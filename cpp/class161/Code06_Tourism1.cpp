// 旅游，java版 的 C++17 移植
// 一共有n个城市，给定n-1条边，城市连成一棵树，每个城市给定初始的宝石价格
// 一共有m条操作，操作类型如下
// 操作 x y v : 城市x到城市y的最短路途中，你可以选择一城买入宝石
//              继续行进的过程中，再选一城卖出宝石，以此获得利润
//              打印你能获得的最大利润，如果为负数，打印0
//              当你结束旅途后，沿途所有城市的宝石价格增加v
// 1 <= n、m <= 5 * 10^4
// 0 <= 任何时候的宝石价格 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3976
//
// 移植说明：
// 1. max / min 改名为 maxv / minv，避开 std::max / std::min。
// 2. java 的 int[] ans 四元组在 C++ 里就是 int ans[4]，按指针传，逻辑照抄：
//    ans[0]=max、ans[1]=min、ans[2]=lprofit、ans[3]=rprofit。
// 3. main 调迭代版 dfs3 / dfs4；递归版 dfs1 / dfs2 保留作对照。
// 4. 题目保证价格始终在 [0, 1e9]，所以 max-min 与加法都不会溢出 int。

#include <iostream>
#include <cstring>
#include <algorithm>

const int MAXN = 50001;
const int INF = 1000000001;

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
int minv[MAXN << 2];
int lprofit[MAXN << 2];
int rprofit[MAXN << 2];
// 线段树范围增加的懒更新信息
int addTag[MAXN << 2];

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

// 左info接右info，lprofit 是从左往右"先买后卖"，rprofit 是从右往左"先买后卖"
void up(int i) {
	int l = i << 1, r = i << 1 | 1;
	maxv[i] = std::max(maxv[l], maxv[r]);
	minv[i] = std::min(minv[l], minv[r]);
	lprofit[i] = std::max(std::max(lprofit[l], lprofit[r]), maxv[r] - minv[l]);
	rprofit[i] = std::max(std::max(rprofit[l], rprofit[r]), maxv[l] - minv[r]);
}

void lazy(int i, int v) {
	maxv[i] += v;
	minv[i] += v;
	addTag[i] += v;
}

void down(int i) {
	if (addTag[i] != 0) {
		lazy(i << 1, addTag[i]);
		lazy(i << 1 | 1, addTag[i]);
		addTag[i] = 0;
	}
}

void build(int l, int r, int i) {
	if (l == r) {
		maxv[i] = minv[i] = arr[seg[l]];
	} else {
		int mid = (l + r) / 2;
		build(l, mid, i << 1);
		build(mid + 1, r, i << 1 | 1);
		up(i);
	}
}

void add(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		lazy(i, jobv);
	} else {
		down(i);
		int mid = (l + r) / 2;
		if (jobl <= mid) {
			add(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

// ans 是"更左侧"那部分的信息，把右边一段 rmax/rmin/rlpro/rrpro 接上去
void merge(int* ans, int rmax, int rmin, int rlpro, int rrpro) {
	int lmax = ans[0];
	int lmin = ans[1];
	int llpro = ans[2];
	int lrpro = ans[3];
	ans[0] = std::max(lmax, rmax);
	ans[1] = std::min(lmin, rmin);
	ans[2] = std::max(std::max(llpro, rlpro), rmax - lmin);
	ans[3] = std::max(std::max(lrpro, rrpro), lmax - rmin);
}

// 按中序从左到右把命中的线段树结点依次 merge 进 ans
void query(int* ans, int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		merge(ans, maxv[i], minv[i], lprofit[i], rprofit[i]);
	} else {
		down(i);
		int mid = (l + r) / 2;
		if (jobl <= mid) {
			query(ans, jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			query(ans, jobl, jobr, mid + 1, r, i << 1 | 1);
		}
	}
}

void query(int* ans, int jobl, int jobr) {
	ans[0] = -INF;
	ans[1] = INF;
	ans[2] = 0;
	ans[3] = 0;
	query(ans, jobl, jobr, 1, n, 1);
}

void clone(int* a, int* b) {
	a[0] = b[0];
	a[1] = b[1];
	a[2] = b[2];
	a[3] = b[3];
}

int compute(int x, int y, int v) {
	int tmpx = x, tmpy = y;
	int xpath[4] = { -INF, INF, 0, 0 };
	int ypath[4] = { -INF, INF, 0, 0 };
	int cur[4];
	// xpath 最终是 lca -> x 的方向，ypath 是 lca -> y 的方向（都按 dfn 从左到右）
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			query(cur, dfn[top[y]], dfn[y]);
			merge(cur, ypath[0], ypath[1], ypath[2], ypath[3]);
			clone(ypath, cur);
			y = fa[top[y]];
		} else {
			query(cur, dfn[top[x]], dfn[x]);
			merge(cur, xpath[0], xpath[1], xpath[2], xpath[3]);
			clone(xpath, cur);
			x = fa[top[x]];
		}
	}
	if (dep[x] <= dep[y]) {
		query(cur, dfn[x], dfn[y]);
		merge(cur, ypath[0], ypath[1], ypath[2], ypath[3]);
		clone(ypath, cur);
	} else {
		query(cur, dfn[y], dfn[x]);
		merge(cur, xpath[0], xpath[1], xpath[2], xpath[3]);
		clone(xpath, cur);
	}
	// x 侧走向是右到左 -> rprofit；y 侧是左到右 -> lprofit；跨 lca 的一笔买卖 -> max(y) - min(x)
	int ans = std::max(std::max(xpath[3], ypath[2]), ypath[0] - xpath[1]);
	x = tmpx;
	y = tmpy;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			add(dfn[top[y]], dfn[y], v, 1, n, 1);
			y = fa[top[y]];
		} else {
			add(dfn[top[x]], dfn[x], v, 1, n, 1);
			x = fa[top[x]];
		}
	}
	add(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), v, 1, n, 1);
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
	memset(maxv, 0, sizeof(maxv));
	memset(minv, 0, sizeof(minv));
	memset(lprofit, 0, sizeof(lprofit));
	memset(rprofit, 0, sizeof(rprofit));
	memset(addTag, 0, sizeof(addTag));
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n;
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
	std::cin >> m;
	for (int i = 1, x, y, v; i <= m; i++) {
		std::cin >> x >> y >> v;
		std::cout << compute(x, y, v) << "\n";
	}
	return 0;
}
#endif