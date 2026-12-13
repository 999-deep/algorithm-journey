// 树上k级祖先，C++版
// 一共有n个节点，编号1~n，给定一个长度为n的数组arr，表示依赖关系
// 如果arr[i] = j，表示i号节点的父节点是j，如果arr[i] == 0，表示i号节点是树头
// 一共有m条查询，每条查询 x k : 打印x往上走k步的祖先节点编号
// 题目要求预处理的时间复杂度O(n * log n)，处理每条查询的时间复杂度O(1)
// 题目要求强制在线，必须按顺序处理每条查询，如何得到每条查询的入参，请打开测试链接查看
// 1 <= n <= 5 * 10^5
// 1 <= m <= 5 * 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P5903
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 Java 文件里这段 C++ 是整段注释，本次移植把注释取消并补成可编译文件；
//      按规范去掉了万能头、去掉了 using namespace std、把清空挪进 init()；
//      up / down 改名为 upArr / downArr，和 setUp / getUp 区分开，含义不变

#include <iostream>
#include <algorithm>

using ui = unsigned int;

const int MAXN = 500001;
const int MAXP = 20;

int n, m;
ui s;
int root;

int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cntg = 0;

int stjump[MAXN][MAXP];
int dep[MAXN];
int len[MAXN];
int son[MAXN];
int top[MAXN];
int dfn[MAXN];
int cntd = 0;

int high[MAXN];
int upArr[MAXN];
int downArr[MAXN];

ui get(ui x) {
	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	s = x;
	return x;
}

void setUp(int u, int i, int v) {
	upArr[dfn[u] + i] = v;
}

int getUp(int u, int i) {
	return upArr[dfn[u] + i];
}

void setDown(int u, int i, int v) {
	downArr[dfn[u] + i] = v;
}

int getDown(int u, int i) {
	return downArr[dfn[u] + i];
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

void dfs1(int u, int f) {
	stjump[u][0] = f;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	dep[u] = dep[f] + 1;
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

void dfs2(int u, int t) {
	top[u] = t;
	dfn[u] = ++cntd;
	if (son[u] == 0) {
		return;
	}
	dfs2(son[u], t);
	for (int e = head[u]; e > 0; e = nxt[e]) {
		int v = to[e];
		if (v != stjump[u][0] && v != son[u]) {
			dfs2(v, v);
		}
	}
}

void prepare() {
	dfs1(root, 0);
	dfs2(root, root);
	high[0] = -1;
	for (int i = 1; i <= n; i++) {
		high[i] = high[i / 2] + 1;
	}
	for (int u = 1; u <= n; u++) {
		if (top[u] == u) {
			for (int i = 0, a = u, b = u; i < len[u]; i++, a = stjump[a][0], b = son[b]) {
				setUp(u, i, a);
				setDown(u, i, b);
			}
		}
	}
}

int query(int x, int k) {
	if (k == 0) {
		return x;
	}
	if (k == (1 << high[k])) {
		return stjump[x][high[k]];
	}
	x = stjump[x][high[k]];
	k -= 1 << high[k];
	k -= dep[x] - dep[top[x]];
	x = top[x];
	return (k >= 0) ? getUp(x, k) : getDown(x, -k);
}

// 清空，n 必须先读入
void init() {
	cntg = 0;
	cntd = 0;
	root = 0;
	std::fill(head, head + n + 2, 0);
	std::fill(son, son + n + 2, 0);
	std::fill(top, top + n + 2, 0);
	std::fill(dfn, dfn + n + 2, 0);
	std::fill(len, len + n + 2, 0);
	std::fill(upArr, upArr + n + 2, 0);
	std::fill(downArr, downArr + n + 2, 0);
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m >> s;
	init();
	for (int i = 1, father; i <= n; i++) {
		std::cin >> father;
		if (father == 0) {
			root = i;
		} else {
			addEdge(father, i);
		}
	}
	prepare();
	long long ans = 0;
	for (int i = 1, x, k, lastAns = 0; i <= m; i++) {
		x = (int) ((get(s) ^ (ui) lastAns) % (ui) n + 1);
		k = (int) ((get(s) ^ (ui) lastAns) % (ui) dep[x]);
		lastAns = query(x, k);
		ans ^= (long long) i * lastAns;
	}
	std::cout << ans << '\n';
	return 0;
}

#endif