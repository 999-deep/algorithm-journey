// 树上启发式合并模版题，java版
// 一共有n个节点，编号1~n，给定n-1条边，所有节点连成一棵树，1号节点为树头
// 每个节点给定一种颜色值，一共有m条查询，每条查询给定参数x
// 每条查询打印x为头的子树上，一共有多少种不同的颜色
// 1 <= n、m、颜色值 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/U41492
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt；其余名字、注释、结构全部照原版
// 2）Java 的 StreamTokenizer 换成 cin（关同步），输入格式不变
// 3）清空动作集中到 init()，main 和 tests.cpp 显式调用（BSS 静态数组本来就零初始化）
// 4）dfs1 / dfs2 / effect / cancel 都是递归，n = 1e5 的链上递归深度 1e5，
//    本机运行要加 -Wl,--stack,268435456

#include <iostream>
#include <cstring>

const int MAXN = 100001;

int n, m;

// 每个节点的颜色
int arr[MAXN];

// 链式前向星
int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cnt = 0;

// 树链剖分
int fa[MAXN];
int siz[MAXN];
int son[MAXN];

// 树上启发式合并
// colorCnt[i] = j，表示i这种颜色出现了j次
int colorCnt[MAXN];
int ans[MAXN];
int diffColors = 0;

void addEdge(int u, int v) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt;
}

// 重链剖分
void dfs1(int u, int f) {
	fa[u] = f;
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

// 子树u每个节点贡献信息
void effect(int u) {
	if (++colorCnt[arr[u]] == 1) {
		diffColors++;
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u]) {
			effect(v);
		}
	}
}

// 子树u每个节点取消贡献
void cancel(int u) {
	if (--colorCnt[arr[u]] == 0) {
		diffColors--;
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u]) {
			cancel(v);
		}
	}
}

// 树上启发式合并的过程
void dfs2(int u, int keep) {
	// 遍历轻儿子的子树，统计子树的答案，然后取消贡献
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, 0);
		}
	}
	// 遍历重儿子的子树，统计子树的答案，然后保留贡献
	if (son[u] != 0) {
		dfs2(son[u], 1);
	}
	// 当前节点贡献信息
	if (++colorCnt[arr[u]] == 1) {
		diffColors++;
	}
	// 遍历轻儿子的子树，重新贡献一遍
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			effect(v);
		}
	}
	// 记录子树u的答案
	ans[u] = diffColors;
	// 如果u是上级节点的轻儿子，子树u的贡献取消，否则保留
	if (keep == 0) {
		cancel(u);
	}
}

// 多组复用：把上一组留下的状态清干净
void init() {
	cnt = 0;
	diffColors = 0;
	std::memset(head, 0, sizeof(head));
	std::memset(fa, 0, sizeof(fa));
	std::memset(siz, 0, sizeof(siz));
	std::memset(son, 0, sizeof(son));
	std::memset(colorCnt, 0, sizeof(colorCnt));
	std::memset(ans, 0, sizeof(ans));
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	dfs1(1, 0);
	dfs2(1, 0);
	std::cin >> m;
	for (int i = 1, cur; i <= m; i++) {
		std::cin >> cur;
		std::cout << ans[cur] << "\n";
	}
	return 0;
}

#endif
