// 树上分块模版题，重链序列分块，C++版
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
// 2）（重名改名：小根堆/算法库里的 next → nxt）
//    链式前向星的 next 数组在 C++ 里会和 <algorithm> 的 std::next 撞名（std 里还有 next），
//    统一改名 nxt，其它名字保持原样
// 3）（栈深提醒：本文件保留递归版 dfs1 / dfs2）
//    C++ 用 std::bitset<MAXV> 替掉了 java 手写的 BitSet，mex 用逐位扫描（MAXV 只要 30001 位，
//    扫一遍是 O(MAXV / 64) 的内存遍历，实测不慢）。
//    递归版在 n = 10^5 的链上会爆栈（Windows 默认栈 1MB，Linux 判题机一般 8MB~256MB），
//    真怕爆栈就用 Code05_HLD1.cpp 里的迭代版 dfs3 / dfs4，两者逻辑等价
// 4）ans.count() 对应 java 的 getOnes()，mex 对应 java 的 BitSet.mex()

#include <iostream>
#include <algorithm>
#include <bitset>
#include <cmath>
#include <cstring>

const int MAXN = 100001;

const int MAXB = 401;

const int MAXV = 30001;

int n, m, f, k;

int arr[MAXN];

int head[MAXN];

int nxt[MAXN << 1];

int to[MAXN << 1];

int cntg;

int fa[MAXN];

int dep[MAXN];

int siz[MAXN];

int son[MAXN];

int top[MAXN];

int dfn[MAXN];

int val[MAXN];

int cntd;

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

std::bitset<MAXV> bitSet[MAXB];

std::bitset<MAXV> ans;

void init() {
	cntg = 0;
	cntd = 0;
	memset(head, 0, sizeof(head));
	memset(son, 0, sizeof(son));
	memset(fa, 0, sizeof(fa));
	memset(dep, 0, sizeof(dep));
	memset(siz, 0, sizeof(siz));
	memset(top, 0, sizeof(top));
	memset(dfn, 0, sizeof(dfn));
	ans.reset();
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int fth) {
	fa[u] = fth;
	dep[u] = dep[fth] + 1;
	siz[u] = 1;
	for (int e = head[u], v; e; e = nxt[e]) {
		v = to[e];
		if (v != fth) {
			dfs1(v, u);
		}
	}
	for (int e = head[u]; e; e = nxt[e]) {
		int v = to[e];
		if (v != fth) {
			siz[u] += siz[v];
			if (!son[u] || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}
}

void dfs2(int u, int t) {
	top[u] = t;
	dfn[u] = ++cntd;
	val[cntd] = arr[u];
	if (!son[u]) {
		return;
	}
	dfs2(son[u], t);
	for (int e = head[u], v; e; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, v);
		}
	}
}

void query(int l, int r) {
	if (bi[l] == bi[r]) {
		for (int i = l; i <= r; i++) {
			ans[val[i]] = 1;
		}
	} else {
		for (int i = l; i <= br[bi[l]]; i++) {
			ans[val[i]] = 1;
		}
		for (int i = bl[bi[r]]; i <= r; i++) {
			ans[val[i]] = 1;
		}
		for (int i = bi[l] + 1; i <= bi[r] - 1; i++) {
			ans |= bitSet[i];
		}
	}
}

void updateAns(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) {
			std::swap(x, y);
		}
		query(dfn[top[x]], dfn[x]);
		x = fa[top[x]];
	}
	query(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]));
}

void prepare() {
	dfs1(1, 0);
	dfs2(1, 1);
	blen = std::max(1, (int) std::sqrt(n * 20));
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
		bitSet[i].reset();
		for (int j = bl[i]; j <= br[i]; j++) {
			bitSet[i][val[j]] = 1;
		}
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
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