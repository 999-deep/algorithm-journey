// 主导颜色累加和，java版
// 一共有n个节点，编号1~n，给定n-1条边，所有节点连成一棵树，1号节点为树头
// 每个节点给定一种颜色值，主导颜色累加和定义如下
// 以x为头的子树上，哪种颜色出现最多，那种颜色就是主导颜色，主导颜色可能不止一种
// 所有主导颜色的值累加起来，每个主导颜色只累加一次，就是该子树的主导颜色累加和
// 打印1~n每个节点为头的子树的主导颜色累加和
// 1 <= n、颜色值 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF600E
// 测试链接 : https://codeforces.com/problemset/problem/600/E
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt
// 2）Java 的 StreamTokenizer 换成 cin（关同步）
// 3）清空动作集中到 init()，main 和 tests.cpp 显式调用
// 4）ans 是 long long（颜色值累加，最坏 1e5 个点全是不同颜色 ⇒ 5e9，int 装不下）
// 5）dfs1 / dfs2 / effect / cancel 都是递归，深链要加 -Wl,--stack,268435456

#include <iostream>
#include <cstring>

const int MAXN = 100001;
int n;
int color[MAXN];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cnt = 0;

int fa[MAXN];
int siz[MAXN];
int son[MAXN];

int colorCnt[MAXN];
int maxCnt[MAXN];
long long ans[MAXN];

void addEdge(int u, int v) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt;
}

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

void effect(int u, int h) {
	colorCnt[color[u]]++;
	if (colorCnt[color[u]] == maxCnt[h]) {
		ans[h] += color[u];
	} else if (colorCnt[color[u]] > maxCnt[h]) {
		maxCnt[h] = colorCnt[color[u]];
		ans[h] = color[u];
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u]) {
			effect(v, h);
		}
	}
}

void cancel(int u) {
	colorCnt[color[u]] = 0;
	maxCnt[u] = 0;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u]) {
			cancel(v);
		}
	}
}

void dfs2(int u, int keep) {
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, 0);
		}
	}
	if (son[u] != 0) {
		dfs2(son[u], 1);
	}
	maxCnt[u] = maxCnt[son[u]];
	ans[u] = ans[son[u]];
	colorCnt[color[u]]++;
	if (colorCnt[color[u]] == maxCnt[u]) {
		ans[u] += color[u];
	} else if (colorCnt[color[u]] > maxCnt[u]) {
		maxCnt[u] = colorCnt[color[u]];
		ans[u] = color[u];
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			effect(v, u);
		}
	}
	if (keep == 0) {
		cancel(u);
	}
}

// 多组复用：把上一组留下的状态清干净
void init() {
	cnt = 0;
	std::memset(color, 0, sizeof(color));
	std::memset(head, 0, sizeof(head));
	std::memset(nxt, 0, sizeof(nxt));
	std::memset(to, 0, sizeof(to));
	std::memset(fa, 0, sizeof(fa));
	std::memset(siz, 0, sizeof(siz));
	std::memset(son, 0, sizeof(son));
	std::memset(colorCnt, 0, sizeof(colorCnt));
	std::memset(maxCnt, 0, sizeof(maxCnt));
	std::memset(ans, 0, sizeof(ans));
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	for (int i = 1; i <= n; i++) {
		std::cin >> color[i];
	}
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs1(1, 0);
	dfs2(1, 0);
	for (int i = 1; i <= n; i++) {
		std::cout << ans[i] << " ";
	}
	std::cout << "\n";
	return 0;
}

#endif