// 树上分块模版题，随机撒点，C++版
// 一共有n个节点，每个节点有点权，给定n-1条边，所有节点连成一棵树
// 接下来有m条操作，每条操作都要打印两个答案，描述如下
// 操作 k x1 y1 x2 y2 .. (一共k个点对)
// 每个点对(x, y)，在树上都有从x到y的路径，那么k个点对就有k条路径
// 先打印k条路径上不同点权的数量，再打印点权集合中没有出现的最小非负数(mex)
// 1 <= n、点对总数 <= 10^5    点权 <= 30000
// 题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P3603
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// C++ 移植说明：
// 1）原版注释里的 #include <bits/stdc++.h> 换成显式头文件
// 2）（重名改名：next → nxt）
//    链式前向星的 next 数组会和 <algorithm> 的 std::next 撞名，统一改名 nxt
// 3）C++ 用 std::bitset<MAXV> 替掉 java 手写的 BitSet，
//    count() 对应 getOnes()，mex 用逐位扫描（同 Code05_HLD2.cpp）
// 4）随机撒点保持原版的 srand(time(0)) + rand() % n + 1
// 5）栈深：本文件保留递归版 dfs，n = 10^5 的链上会爆栈，
//    需要稳过就用 Code06_Random1.cpp 的迭代版 dfs2（逻辑等价）

#include <iostream>
#include <algorithm>
#include <bitset>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <ctime>

const int MAXN = 100001;

const int MAXB = 401;

const int MAXV = 30001;

const int MAXP = 17;

int n, m, f, k;

int arr[MAXN];

int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

int cntg;

int dep[MAXN];

int stjump[MAXN][MAXP];

int markNum;

bool vis[MAXN];

int markNode[MAXN];

int kthMark[MAXN];

int up[MAXN];

std::bitset<MAXV> downSet[MAXB];

std::bitset<MAXV> ans;

void init() {
	cntg = 0;
	memset(head, 0, sizeof(head));
	memset(dep, 0, sizeof(dep));
	memset(stjump, 0, sizeof(stjump));
	memset(vis, 0, sizeof(vis));
	memset(kthMark, 0, sizeof(kthMark));
	memset(up, 0, sizeof(up));
	markNum = 0;
	ans.reset();
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs(int u, int fth) {
	dep[u] = dep[fth] + 1;
	stjump[u][0] = fth;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int e = head[u]; e; e = nxt[e]) {
		if (to[e] != fth) {
			dfs(to[e], u);
		}
	}
}

int lca(int a, int b) {
	if (dep[a] < dep[b]) {
		std::swap(a, b);
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (dep[stjump[a][p]] >= dep[b]) {
			a = stjump[a][p];
		}
	}
	if (a == b) {
		return a;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (stjump[a][p] != stjump[b][p]) {
			a = stjump[a][p];
			b = stjump[b][p];
		}
	}
	return stjump[a][0];
}

void query(int x, int xylca) {
	while (kthMark[x] == 0 && x != xylca) {
		ans[arr[x]] = 1;
		x = stjump[x][0];
	}
	while (up[x] && dep[up[x]] > dep[xylca]) {
		ans |= downSet[kthMark[x]];
		x = up[x];
	}
	while (x != xylca) {
		ans[arr[x]] = 1;
		x = stjump[x][0];
	}
}

void updateAns(int x, int y) {
	int xylca = lca(x, y);
	query(x, xylca);
	query(y, xylca);
	ans[arr[xylca]] = 1;
}

void prepare() {
	dfs(1, 0);
	int len = (int) std::sqrt(n * 10);
	markNum = (n + len - 1) / len;
	for (int b = 1, pick; b <= markNum; b++) {
		do {
			pick = rand() % n + 1;
		} while (vis[pick]);
		vis[pick] = true;
		markNode[b] = pick;
		kthMark[pick] = b;
	}
	for (int b = 1, c; b <= markNum; b++) {
		downSet[b].reset();
		downSet[b][arr[markNode[b]]] = 1;
		c = stjump[markNode[b]][0];
		while (c != 0) {
			if (kthMark[c] > 0) {
				up[markNode[b]] = c;
				break;
			} else {
				downSet[b][arr[c]] = 1;
				c = stjump[c][0];
			}
		}
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	srand((unsigned int) time(0));
	std::cin >> n >> m >> f;
	init();
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	prepare();
	for (int i = 1, lastAns = 0; i <= m; i++) {
		ans.reset();
		std::cin >> k;
		for (int j = 1, x, y; j <= k; j++) {
			std::cin >> x >> y;
			if (f) {
				x ^= lastAns;
				y ^= lastAns;
			}
			updateAns(x, y);
		}
		int ans1 = (int) ans.count();
		int ans2 = MAXV;
		for (int i = 0; i < MAXV; i++) {
			if (ans[i] == 0) {
				ans2 = i;
				break;
			}
		}
		std::cout << ans1 << ' ' << ans2 << '\n';
		lastAns = ans1 + ans2;
	}
	return 0;
}

#endif