// 长链剖分优化动态规划模版题，C++版
// 一共有n个节点，给定n-1条边，所有节点连成一棵树，规定1号节点是头
// 规定任何点到自己的距离为0
// 定义d(u, x)，以u为头的子树中，到u的距离为x的节点数
// 对于每个点u，想知道哪个尽量小的x，能取得最大的d(u, x)值
// 打印每个点的答案x
// 1 <= n <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/CF1009F
// 测试链接 : https://codeforces.com/problemset/problem/1009/F
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 Java 文件里这段 C++ 是整段注释，本次移植把注释取消并补成可编译文件；
//      按规范去掉了万能头、去掉了 using namespace std、把清空挪进 init()；
//      n = 10^6 时递归 dfs1 / dfs2 要开大栈（-Wl,--stack,268435456），否则会爆

#include <iostream>
#include <algorithm>

const int MAXN = 1000001;
int n;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

int len[MAXN];
int son[MAXN];
int dfn[MAXN];
int cntd = 0;

int dp[MAXN];
int ansx[MAXN];

void setdp(int u, int i, int v) {
	dp[dfn[u] + i] = v;
}

int getdp(int u, int i) {
	return dp[dfn[u] + i];
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int fa) {
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != fa) {
			dfs1(v, u);
		}
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != fa) {
			if (son[u] == 0 || len[son[u]] < len[v]) {
				son[u] = v;
			}
		}
	}
	len[u] = len[son[u]] + 1;
}

void dfs2(int u, int fa) {
	dfn[u] = ++cntd;
	setdp(u, 0, 1);
	ansx[u] = 0;
	if (son[u] == 0) {
		return;
	}
	dfs2(son[u], u);
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != fa && v != son[u]) {
			dfs2(v, u);
		}
	}
	ansx[u] = ansx[son[u]] + 1;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != fa && v != son[u]) {
			for (int i = 1; i <= len[v]; i++) {
				setdp(u, i, getdp(u, i) + getdp(v, i - 1));
				if (getdp(u, i) > getdp(u, ansx[u]) || (getdp(u, i) == getdp(u, ansx[u]) && i < ansx[u])) {
					ansx[u] = i;
				}
			}
		}
	}
	if (getdp(u, ansx[u]) == 1) {
		ansx[u] = 0;
	}
}

// 清空，n 必须先读入
void init() {
	cntg = 0;
	cntd = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(len, len + n + 2, 0);
	std::fill(dfn, dfn + n + 2, 0);
	std::fill(dp, dp + n + 2, 0);
	std::fill(ansx, ansx + n + 2, 0);
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	for (int i = 1, x, y; i < n; i++) {
		std::cin >> x >> y;
		addEdge(x, y);
		addEdge(y, x);
	}
	dfs1(1, 0);
	dfs2(1, 0);
	for (int i = 1; i <= n; i++) {
		std::cout << ansx[i] << "\n";
	}
	return 0;
}

#endif