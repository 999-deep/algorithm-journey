// 更为厉害，java版
// 为了方便理解，我改写了题意，但是改写的题意和原始题意等效
// 有n个节点，编号1~n，给定n-1条边，连成一棵树，1号点是树头
// 如果x是y的祖先节点，认为"x比y更厉害"
// 如果x到y的路径上，边的数量 <= 某个常数，认为"x和y是邻居"
// 一共有m条查询，每条查询 a k : 打印有多少三元组(a, b, c)满足如下规定
// a、b、c为三个不同的点；a和b都比c厉害；a和b是邻居，路径边的数量 <= 给定的k
// 1 <= n、m、k <= 3 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3899
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）left / right / next / size 与 std::left / std::right / std::next / std::size 同名，
//    按规范改成 ls / rs / nxt / siz，含义不变
// 2）sum 在 Java 里是 long[]，C++ 用 long long
// 3）初始化（cntg、cntt、cntd、depth、head）单独放进 init()，main / tests 里显式调用

#include <iostream>
#include <algorithm>

const int MAXN = 300001;

const int MAXT = MAXN * 22;

int n, m, depth;

// 链式前向星需要
int head[MAXN];

int to[MAXN << 1];

int nxt[MAXN << 1];

int cntg = 0;

// 可持久化线段树需要
int root[MAXN];

int ls[MAXT];

int rs[MAXT];

long long sum[MAXT];

int cntt = 0;

// dfs需要
// deep[i] : i号节点的深度
int deep[MAXN];

// size[i] : 以i号节点为头的树，有多少个节点
int siz[MAXN];

// dfn[i] : i号节点的dfn序号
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
	sum[rt] = 0;
	if (l < r) {
		int mid = (l + r) / 2;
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
		int mid = (l + r) / 2;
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
	int mid = (l + r) / 2;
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
	deep[u] = deep[f] + 1;
	depth = std::max(depth, deep[u]);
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
	root[dfn[u]] = add(deep[u], siz[u] - 1, 1, depth, root[dfn[u] - 1]);
	for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
		if (to[ei] != f) {
			dfs2(to[ei], u);
		}
	}
}

// dfs1、dfs2，分别改成迭代版，dfs3、dfs4
// 讲解118，详解了从递归版改迭代版
int ufe[MAXN][3];

int stackSize, u, f, e;

void push(int u, int f, int e) {
	ufe[stackSize][0] = u;
	ufe[stackSize][1] = f;
	ufe[stackSize][2] = e;
	stackSize++;
}

void pop() {
	--stackSize;
	u = ufe[stackSize][0];
	f = ufe[stackSize][1];
	e = ufe[stackSize][2];
}

// dfs1的迭代版
void dfs3() {
	stackSize = 0;
	push(1, 0, -1);
	while (stackSize > 0) {
		pop();
		if (e == -1) {
			deep[u] = deep[f] + 1;
			depth = std::max(depth, deep[u]);
			siz[u] = 1;
			dfn[u] = ++cntd;
			e = head[u];
		} else {
			e = nxt[e];
		}
		if (e != 0) {
			push(u, f, e);
			if (to[e] != f) {
				push(to[e], u, -1);
			}
		} else {
			for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
				if (to[ei] != f) {
					siz[u] += siz[to[ei]];
				}
			}
		}
	}
}

// dfs2的迭代版
void dfs4() {
	stackSize = 0;
	push(1, 0, -1);
	while (stackSize > 0) {
		pop();
		if (e == -1) {
			root[dfn[u]] = add(deep[u], siz[u] - 1, 1, depth, root[dfn[u] - 1]);
			e = head[u];
		} else {
			e = nxt[e];
		}
		if (e != 0) {
			push(u, f, e);
			if (to[e] != f) {
				push(to[e], u, -1);
			}
		}
	}
}

void prepare() {
	depth = 0;
	dfs3(); // 使用迭代版防止爆栈
	root[0] = build(1, depth);
	dfs4(); // 使用迭代版防止爆栈
}

long long compute(int a, int k) {
	long long ans = (long long) (siz[a] - 1) * std::min(k, deep[a] - 1);
	ans += query(deep[a] + 1, deep[a] + k, 1, depth, root[dfn[a] - 1], root[dfn[a] + siz[a] - 1]);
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