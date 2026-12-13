// 软件包管理器，C++版（原 java 文件里被注释掉的那份 C++ 实现，放开 + 整理）
// 一共有n个软件，编号0~n-1，0号软件不依赖任何软件，其他每个软件都仅依赖一个软件
// 依赖关系由数组形式给出，题目保证不会出现循环依赖
// 一开始所有软件都是没有安装的，如果a依赖b，那么安装a需要安装b，同时卸载b需要卸载a
// 一共有m条操作，每种操作是如下2种类型中的一种
// 操作 install x    : 安装x，如果x已经安装打印0，否则打印有多少个软件的状态需要改变
// 操作 uninstall x  : 卸载x，如果x没有安装打印0，否则打印有多少个软件的状态需要改变
// 测试链接 : https://www.luogu.com.cn/problem/P2146
//
// 移植说明：
// 1. 字段叫 update，方法叫 updateRange（原注释里的 C++ 就是这么躲同名冲突的）。
// 2. 递归 dfs 版，n <= 1e5 的深链建议加 -Wl,--stack,268435456。
// 3. abs 用 std::abs（<cstdlib>），避免和 C 的 abs(int) 依赖隐式声明。

#include <iostream>
#include <cstring>
#include <string>
#include <cstdlib>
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
bool update[MAXN << 2];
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
}

void lazy(int i, int v, int len) {
	sum[i] = v * len;
	update[i] = true;
	change[i] = v;
}

void down(int i, int ln, int rn) {
	if (update[i]) {
		lazy(i << 1, change[i], ln);
		lazy(i << 1 | 1, change[i], rn);
		update[i] = false;
	}
}

void updateRange(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		lazy(i, jobv, r - l + 1);
	} else {
		int mid = (l + r) / 2;
		down(i, mid - l + 1, r - mid);
		if (jobl <= mid) {
			updateRange(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			updateRange(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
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

void pathUpdate(int x, int v) {
	int y = 1;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			updateRange(dfn[top[y]], dfn[y], v, 1, n, 1);
			y = fa[top[y]];
		} else {
			updateRange(dfn[top[x]], dfn[x], v, 1, n, 1);
			x = fa[top[x]];
		}
	}
	updateRange(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), v, 1, n, 1);
}

int install(int x) {
	int pre = sum[1];
	pathUpdate(x, 1);
	int post = sum[1];
	return std::abs(post - pre);
}

int uninstall(int x) {
	int pre = sum[1];
	updateRange(dfn[x], dfn[x] + siz[x] - 1, 0, 1, n, 1);
	int post = sum[1];
	return std::abs(post - pre);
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
	memset(sum, 0, sizeof(sum));
	memset(update, 0, sizeof(update));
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
	dfs1(1, 0);
	dfs2(1, 1);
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