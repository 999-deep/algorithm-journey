// 火热旅馆，C++版
// 一共有n个节点，给定n-1条边，所有节点连成一棵树
// 三个点构成一个点组(a, b, c)，打乱顺序认为是同一个点组
// 求树上有多少点组，内部任意两个节点之间的距离是一样的
// 1 <= n <= 10^5
// 答案一定在long类型范围内
// 测试链接 : https://www.luogu.com.cn/problem/P5904
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 Java 文件里这段 C++ 是整段注释，本次移植把注释取消并补成可编译文件；
//      按规范去掉了万能头、去掉了 using namespace std、把清空挪进 init()；
//      dfs1 的形参 f 会遮蔽全局数组 f（dfs1 内部不用数组 f），原样保留

#include <iostream>
#include <algorithm>

const int MAXN = 100001;
int n;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

int fa[MAXN];
int son[MAXN];
int len[MAXN];
int cntd = 0;

int fid[MAXN];
int gid[MAXN];
long long f[MAXN];
long long g[MAXN << 1];
long long ans = 0;

void setf(int u, int i, long long v) {
	f[fid[u] + i] = v;
}

long long getf(int u, int i) {
	return f[fid[u] + i];
}

void setg(int u, int i, long long v) {
	g[gid[u] + i] = v;
}

long long getg(int u, int i) {
	return g[gid[u] + i];
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int f) {
	fa[u] = f;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != f) {
			if (son[u] == 0 || len[son[u]] < len[v]) {
				son[u] = v;
			}
		}
	}
	len[u] = len[son[u]] + 1;
}

void dfs2(int u, int top) {
	fid[u] = cntd++;
	if (son[u] == 0) {
		gid[u] = fid[top] * 2;
		return;
	}
	dfs2(son[u], top);
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != son[u] && v != fa[u]) {
			dfs2(v, v);
		}
	}
	gid[u] = gid[son[u]] + 1;
}

void dfs3(int u) {
	setf(u, 0, 1);
	if (son[u] == 0) {
		return;
	}
	dfs3(son[u]);
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != son[u] && v != fa[u]) {
			dfs3(v);
		}
	}
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != son[u] && v != fa[u]) {
			for (int i = 0; i <= len[v]; i++) {
				if (i < len[u] && i - 1 >= 0) {
					ans += getg(u, i) * getf(v, i - 1);
				}
				if (i > 0 && i + 1 < len[v]) {
					ans += getf(u, i) * getg(v, i + 1);
				}
			}
			for (int i = 0; i <= len[v]; i++) {
				if (i + 1 < len[v]) {
					setg(u, i, getg(u, i) + getg(v, i + 1));
				}
				if (i - 1 >= 0) {
					setg(u, i, getg(u, i) + getf(u, i) * getf(v, i - 1));
				}
			}
			for (int i = 0; i <= len[v]; i++) {
				if (i - 1 >= 0) {
					setf(u, i, getf(u, i) + getf(v, i - 1));
				}
			}
		}
	}
	ans += getg(u, 0);
}

// 清空，n 必须先读入
void init() {
	cntg = 0;
	cntd = 0;
	ans = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(len, len + n + 2, 0);
	std::fill(fa, fa + n + 2, 0);
	std::fill(fid, fid + n + 2, 0);
	std::fill(gid, gid + n + 2, 0);
	std::fill(f, f + n + 2, 0);
	int lim = (n + 2) * 2;
	if (lim > (MAXN << 1)) {
		lim = MAXN << 1;
	}
	std::fill(g, g + lim, 0);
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
	dfs2(1, 1);
	dfs3(1);
	std::cout << ans << "\n";
	return 0;
}

#endif