// 软件包管理器，java版 的 C++17 移植
// 一共有n个软件，编号0~n-1，0号软件不依赖任何软件，其他每个软件都仅依赖一个软件
// 依赖关系由数组形式给出，题目保证不会出现循环依赖
// 一开始所有软件都是没有安装的，如果a依赖b，那么安装a需要安装b，同时卸载b需要卸载a
// 一共有m条操作，每种操作是如下2种类型中的一种
// 操作 install x    : 安装x，如果x已经安装打印0，否则打印有多少个软件的状态需要改变
// 操作 uninstall x  : 卸载x，如果x没有安装打印0，否则打印有多少个软件的状态需要改变
// 测试链接 : https://www.luogu.com.cn/problem/P2146
//
// 移植说明：
// 1. java 里字段 update 和 方法 update 同名是合法的，C++ 不行：
//    字段改名 updateTag，方法保留 update，逻辑不变。
// 2. 原 java 注释写 "1 <= n、m <= 10^6"，但数组开的是 MAXN = 100001，
//    P2146 题面实际是 n、q <= 1e5，这里保持 100001 不加，只在笔记里点明注释与题面的出入。
// 3. 0 基编号：读入后统一 +1，树根固定为 1（即依赖森林里那个没有依赖的 0 号软件）。
// 4. main 调迭代版 dfs3 / dfs4；递归版 dfs1 / dfs2 保留作对照。

#include <iostream>
#include <cstring>
#include <string>
#include <algorithm>

const int MAXN = 100001;

int n, m;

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
int cntd = 0;

int sum[MAXN << 2];
bool updateTag[MAXN << 2];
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
	sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

// 线段树重置操作的懒更新
void lazy(int i, int v, int len) {
	sum[i] = v * len;
	updateTag[i] = true;
	change[i] = v;
}

void down(int i, int ln, int rn) {
	if (updateTag[i]) {
		lazy(i << 1, change[i], ln);
		lazy(i << 1 | 1, change[i], rn);
		updateTag[i] = false;
	}
}

void update(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		lazy(i, jobv, r - l + 1);
	} else {
		int mid = (l + r) / 2;
		down(i, mid - l + 1, r - mid);
		if (jobl <= mid) {
			update(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

long long query(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return sum[i];
	}
	int mid = (l + r) / 2;
	down(i, mid - l + 1, r - mid);
	long long ans = 0;
	if (jobl <= mid) {
		ans += query(jobl, jobr, l, mid, i << 1);
	}
	if (jobr > mid) {
		ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
	}
	return ans;
}

// 从1到x的路径上，所有节点值改成v
void pathUpdate(int x, int v) {
	int y = 1;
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

int install(int x) {
	int pre = sum[1];
	pathUpdate(x, 1);
	int post = sum[1];
	return post > pre ? post - pre : pre - post;
}

int uninstall(int x) {
	int pre = sum[1];
	update(dfn[x], dfn[x] + siz[x] - 1, 0, 1, n, 1);
	int post = sum[1];
	return post > pre ? post - pre : pre - post;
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
	memset(sum, 0, sizeof(sum));
	memset(updateTag, 0, sizeof(updateTag));
	memset(change, 0, sizeof(change));
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n;
	for (int u = 2, v; u <= n; u++) {
		std::cin >> v;
		v = v + 1;
		addEdge(v, u);
	}
	dfs3(); // dfs3() 等同于 dfs1(1, 0)，调用迭代版防止爆栈
	dfs4(); // dfs4() 等同于 dfs2(1, 1)，调用迭代版防止爆栈
	std::cin >> m;
	std::string op;
	int x;
	for (int i = 1; i <= m; i++) {
		std::cin >> op >> x;
		x = x + 1;
		if (op == "install") {
			std::cout << install(x) << "\n";
		} else {
			std::cout << uninstall(x) << "\n";
		}
	}
	return 0;
}
#endif