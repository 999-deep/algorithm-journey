// 更为厉害，C++版
// 为了方便理解，我改写了题意，但是改写的题意和原始题意等效
// 有n个节点，编号1~n，给定n-1条边，连成一棵树，1号点是树头
// 如果x是y的祖先节点，认为"x比y更厉害"
// 如果x到y的路径上，边的数量 <= 某个常数，认为"x和y是邻居"
// 一共有m条查询，每条查询 a k : 打印有多少三元组(a, b, c)满足如下规定
// a、b、c为三个不同的点；a和b都比c厉害；a和b是邻居，路径边的数量 <= 给定的k
// 1 <= n、m、k <= 3 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3899
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 Java 文件里这段 C++ 是整段注释，本次移植把注释取消并补成可编译文件；
//      按规范去掉了万能头、去掉了 using namespace std、把清空挪进 init()；
//      这个文件只保留递归版 dfs（原注释版就没有迭代版），n = 3 * 10^5 的链会爆栈，
//      本机跑深链要加 -Wl,--stack,268435456

#include <iostream>
#include <algorithm>

const int MAXN = 300001;
const int MAXT = MAXN * 22;
int n, m, depth;

int head[MAXN];
int to[MAXN << 1];
int nxt[MAXN << 1];
int cntg = 0;

int root[MAXN];
int ls[MAXT];
int rs[MAXT];
long long sum[MAXT];
int cntt = 0;

int dep[MAXN];
int siz[MAXN];
int dfn[MAXN];
int cntd = 0;

void init() {
	cntg = 0;
	cntt = 0;
	cntd = 0;
	depth = 0;
	std::fill(head + 1, head + n + 1, 0);
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

int build(int l, int r) {
	int rt = ++cntt;
	sum[rt] = 0LL;
	if (l < r) {
		int mid = (l + r) >> 1;
		ls[rt] = build(l, mid);
		rs[rt] = build(mid + 1, r);
	}
	return rt;
}

int add(int jobi, long long jobv, int l, int r, int i) {
	int rt = ++cntt;
	ls[rt] = ls[i];
	rs[rt] = rs[i];
	sum[rt] = sum[i] + jobv;
	if (l < r) {
		int mid = (l + r) >> 1;
		if (jobi <= mid) {
			ls[rt] = add(jobi, jobv, l, mid, ls[rt]);
		} else {
			rs[rt] = add(jobi, jobv, mid + 1, r, rs[rt]);
		}
	}
	return rt;
}

long long query(int jobl, int jobr, int l, int r, int u, int v) {
	if (jobl <= l && r <= jobr) {
		return sum[v] - sum[u];
	}
	long long ans = 0;
	int mid = (l + r) >> 1;
	if (jobl <= mid) {
		ans += query(jobl, jobr, l, mid, ls[u], ls[v]);
	}
	if (jobr > mid) {
		ans += query(jobl, jobr, mid + 1, r, rs[u], rs[v]);
	}
	return ans;
}

// 递归版，C++可以通过，java无法通过，递归会爆栈
void dfs1(int u, int f) {
	dep[u] = dep[f] + 1;
	depth = std::max(depth, dep[u]);
	siz[u] = 1;
	dfn[u] = ++cntd;
	for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
		if (to[ei] != f) {
			dfs1(to[ei], u);
		}
	}
	for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
		if (to[ei] != f) {
			siz[u] += siz[to[ei]];
		}
	}
}

// 递归版，C++可以通过，java无法通过，递归会爆栈
void dfs2(int u, int f) {
	root[dfn[u]] = add(dep[u], (long long) siz[u] - 1, 1, depth, root[dfn[u] - 1]);
	for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
		if (to[ei] != f) {
			dfs2(to[ei], u);
		}
	}
}

void prepare() {
	depth = 0;
	dfs1(1, 0);
	root[0] = build(1, depth);
	dfs2(1, 0);
}

long long compute(int a, int k) {
	long long ans = (long long) (siz[a] - 1) * std::min(k, dep[a] - 1);
	ans += query(dep[a] + 1, dep[a] + k, 1, depth, root[dfn[a] - 1], root[dfn[a] + siz[a] - 1]);
	return ans;
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	init();
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	prepare();
	for (int i = 1, a, k; i <= m; i++) {
		std::cin >> a >> k;
		std::cout << compute(a, k) << "\n";
	}
	return 0;
}

#endif