// 重链剖分解决LCA查询，java版 的 C++17 移植
// 一共有n个节点，给定n-1条边，节点连成一棵树，给定头节点编号root
// 一共有m条查询，每条查询给定a和b，打印a和b的最低公共祖先
// 请用树链剖分的方式实现
// 1 <= n、m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3379
//
// 移植说明：
// 1. java 版 main 里调迭代版 dfs3 / dfs4（递归版在 5e5 深链上必爆栈），这里照做。
//    递归版 dfs1 / dfs2 原样保留作对照，不参与运行。
// 2. java 的 MAXN = 500001，fse 是 [MAXN][3] 的 int 二维数组，C++ 版同尺寸（约 6MB）。
// 3. next -> nxt，避开 std::next。

#include <iostream>
#include <cstring>

const int MAXN = 500001;

int n, m, root;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cnt = 0;

int fa[MAXN];
int dep[MAXN];
int siz[MAXN];
int son[MAXN];
int top[MAXN];

void addEdge(int u, int v) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt;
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
	push(root, 0, -1);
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
	push(root, root, -1);
	while (stacksize > 0) {
		pop();
		if (edge == -1) { // edge == -1，表示第一次来到当前节点，并且先处理重儿子
			top[first] = second;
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

int lca(int a, int b) {
	while (top[a] != top[b]) {
		if (dep[top[a]] <= dep[top[b]]) {
			b = fa[top[b]];
		} else {
			a = fa[top[a]];
		}
	}
	return dep[a] <= dep[b] ? a : b;
}

void init() {
	cnt = 0;
	stacksize = 0;
	memset(head, 0, sizeof(head));
	memset(fa, 0, sizeof(fa));
	memset(dep, 0, sizeof(dep));
	memset(siz, 0, sizeof(siz));
	memset(son, 0, sizeof(son));
	memset(top, 0, sizeof(top));
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n >> m >> root;
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs3(); // dfs3() 等同于 dfs1(root, 0)，调用迭代版防止爆栈
	dfs4(); // dfs4() 等同于 dfs2(root, root)，调用迭代版防止爆栈
	for (int i = 1, a, b; i <= m; i++) {
		std::cin >> a >> b;
		std::cout << lca(a, b) << "\n";
	}
	return 0;
}
#endif