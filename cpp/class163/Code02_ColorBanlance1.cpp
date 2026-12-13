// 颜色平衡的子树，java实现递归版
// 一共有n个节点，编号1~n，给定每个节点的颜色值和父亲节点编号
// 输入保证所有节点一定组成一棵树，并且1号节点是树头
// 如果一棵子树中，存在的每种颜色的节点个数都相同，这棵子树叫颜色平衡树
// 打印整棵树中有多少个子树是颜色平衡树
// 1 <= n、颜色值 <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P9233
// 因为树的深度太大，递归函数爆栈了，所以会有两个测试用例无法通过
// 迭代版可以完全通过，就是本节课Code02_ColorBanlance2文件
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt
// 2）Java 的 StreamTokenizer 换成 cin（关同步）
// 3）清空动作集中到 init()，main 和 tests.cpp 显式调用
// 4）本节是 n = 2e5 的深链，Java 递归会爆栈（作者原话：两个测试点过不去）；
//    C++ 递归在加 -Wl,--stack,268435456 时可以过，不加会栈溢出。迭代版见 ...2.cpp

#include <iostream>
#include <cstring>

const int MAXN = 200001;

int n;
int color[MAXN];

int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cnt = 0;

int siz[MAXN];
int son[MAXN];

// colorCnt[i] = j，表示i这种颜色出现了j次
int colorCnt[MAXN];
// colorNum[i] = j，表示出现次数为i的颜色一共有j种
int colorNum[MAXN];
// 颜色平衡子树的个数
int ans = 0;

void addEdge(int u, int v) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt;
}

void dfs1(int u) {
	siz[u] = 1;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		dfs1(to[e]);
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		siz[u] += siz[v];
		if (son[u] == 0 || siz[son[u]] < siz[v]) {
			son[u] = v;
		}
	}
}

void effect(int u) {
	colorCnt[color[u]]++;
	colorNum[colorCnt[color[u]] - 1]--;
	colorNum[colorCnt[color[u]]]++;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		effect(to[e]);
	}
}

void cancel(int u) {
	colorCnt[color[u]]--;
	colorNum[colorCnt[color[u]] + 1]--;
	colorNum[colorCnt[color[u]]]++;
	for (int e = head[u]; e > 0; e = nxt[e]) {
		cancel(to[e]);
	}
}

void dfs2(int u, int keep) {
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != son[u]) {
			dfs2(v, 0);
		}
	}
	if (son[u] != 0) {
		dfs2(son[u], 1);
	}
	colorCnt[color[u]]++;
	colorNum[colorCnt[color[u]] - 1]--;
	colorNum[colorCnt[color[u]]]++;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != son[u]) {
			effect(v);
		}
	}
	if (colorCnt[color[u]] * colorNum[colorCnt[color[u]]] == siz[u]) {
		ans++;
	}
	if (keep == 0) {
		cancel(u);
	}
}

// 多组复用：把上一组留下的状态清干净
void init() {
	cnt = 0;
	ans = 0;
	std::memset(color, 0, sizeof(color));
	std::memset(head, 0, sizeof(head));
	std::memset(nxt, 0, sizeof(nxt));
	std::memset(to, 0, sizeof(to));
	std::memset(siz, 0, sizeof(siz));
	std::memset(son, 0, sizeof(son));
	std::memset(colorCnt, 0, sizeof(colorCnt));
	std::memset(colorNum, 0, sizeof(colorNum));
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	for (int i = 1, father; i <= n; i++) {
		std::cin >> color[i] >> father;
		if (i != 1) {
			addEdge(father, i);
		}
	}
	dfs1(1);
	dfs2(1, 0);
	std::cout << ans << "\n";
	return 0;
}

#endif