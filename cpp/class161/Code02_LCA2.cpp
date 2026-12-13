// 重链剖分解决LCA查询，C++版（原 java 文件里被注释掉的那份 C++ 实现，放开 + 整理）
// 一共有n个节点，给定n-1条边，节点连成一棵树，给定头节点编号root
// 一共有m条查询，每条查询给定a和b，打印a和b的最低公共祖先
// 请用树链剖分的方式实现
// 1 <= n、m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3379
//
// 移植说明：
// 1. 这份是递归 dfs 版：本机跑 5e5 的链必须加 -Wl,--stack,268435456，
//    不加会栈溢出（Java 版同样的递归会直接 StackOverflowError，所以 java 版才切到 dfs3/dfs4）。
// 2. next -> nxt，避免和 std::next 撞名；其余与 java 版逐行一致。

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
	dfs1(root, 0);
	dfs2(root, root);
	for (int i = 1, a, b; i <= m; i++) {
		std::cin >> a >> b;
		std::cout << lca(a, b) << "\n";
	}
	return 0;
}
#endif