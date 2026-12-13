// 路径上的第k小，java版
// 有n个节点，编号1~n，每个节点有权值，有n-1条边，所有节点组成一棵树
// 一共有m条查询，每条查询 u v k : 打印u号点到v号点的路径上，第k小的点权
// 题目有强制在线的要求，上一次打印的答案为lastAns，初始时lastAns = 0
// 每次给定的u、v、k，按照如下方式得到真实的u、v、k，查询完成后更新lastAns
// 真实u = 给定u ^ lastAns
// 真实v = 给定v
// 真实k = 给定k
// 1 <= n、m <= 10^5
// 1 <= arr[i] <= 2^32 - 1
// 测试链接 : https://www.luogu.com.cn/problem/P2633
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）left / right / next / size 与 std::left / std::right / std::next / std::size 同名，
//    按规范改成 ls / rs / nxt / siz，含义不变
// 2）(命名冲突改名，不是原版 bug：原 Java 里写 "int lca = lca(u, v)"，
//    Java 的方法调用和变量名不冲突，能编译；C++ 里局部变量 lca 会遮蔽同名函数，
//    直接编译不过，所以把局部变量改名为 lcaNode)
// 3）(修正原版 bug：题面点权上限是 2^32 - 1，Java 用 int 装不下（(int) in.nval 会截断），
//    C++ 用 long long 存点权，答案也用 long long，别的逻辑不变)
// 4）初始化（cntg、cntt、head）单独放进 init()，main / tests 里显式调用

#include <iostream>
#include <algorithm>

const int MAXN = 100001;

const int MAXP = 20;

const int MAXT = MAXN * MAXP;

int n, m, s;

// 各个节点权值
long long arr[MAXN];

// 收集权值排序并且去重做离散化
long long sorted[MAXN];

// 链式前向星需要
int head[MAXN];

int to[MAXN << 1];

int nxt[MAXN << 1];

int cntg = 0;

// 可持久化线段树需要
int root[MAXN];

int ls[MAXT];

int rs[MAXT];

int siz[MAXT];

int cntt = 0;

// 树上倍增找lca需要
int deep[MAXN];

int stjump[MAXN][MAXP];

void init() {
	cntg = 0;
	cntt = 0;
	std::fill(head + 1, head + n + 1, 0);
}

int kth(long long num) {
	int left = 1, right = s, mid;
	while (left <= right) {
		mid = (left + right) / 2;
		if (sorted[mid] == num) {
			return mid;
		} else if (sorted[mid] < num) {
			left = mid + 1;
		} else {
			right = mid - 1;
		}
	}
	return -1;
}

int build(int l, int r) {
	int rt = ++cntt;
	siz[rt] = 0;
	if (l < r) {
		int mid = (l + r) / 2;
		ls[rt] = build(l, mid);
		rs[rt] = build(mid + 1, r);
	}
	return rt;
}

void prepare() {
	for (int i = 1; i <= n; i++) {
		sorted[i] = arr[i];
	}
	std::sort(sorted + 1, sorted + n + 1);
	s = 1;
	for (int i = 2; i <= n; i++) {
		if (sorted[s] != sorted[i]) {
			sorted[++s] = sorted[i];
		}
	}
	root[0] = build(1, s);
}

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

int insert(int jobi, int l, int r, int i) {
	int rt = ++cntt;
	ls[rt] = ls[i];
	rs[rt] = rs[i];
	siz[rt] = siz[i] + 1;
	if (l < r) {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			ls[rt] = insert(jobi, l, mid, ls[rt]);
		} else {
			rs[rt] = insert(jobi, mid + 1, r, rs[rt]);
		}
	}
	return rt;
}

int query(int jobk, int l, int r, int u, int v, int lca, int lcafa) {
	if (l == r) {
		return l;
	}
	int lsize = siz[ls[u]] + siz[ls[v]] - siz[ls[lca]] - siz[ls[lcafa]];
	int mid = (l + r) / 2;
	if (lsize >= jobk) {
		return query(jobk, l, mid, ls[u], ls[v], ls[lca], ls[lcafa]);
	} else {
		return query(jobk - lsize, mid + 1, r, rs[u], rs[v], rs[lca], rs[lcafa]);
	}
}

// 递归版，C++可以通过，java无法通过，递归会爆栈
void dfs1(int u, int f) {
	root[u] = insert(kth(arr[u]), 1, s, root[f]);
	deep[u] = deep[f] + 1;
	stjump[u][0] = f;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
		if (to[ei] != f) {
			dfs1(to[ei], u);
		}
	}
}

// 迭代版，都可以通过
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
void dfs2() {
	stackSize = 0;
	push(1, 0, -1);
	while (stackSize > 0) {
		pop();
		if (e == -1) {
			root[u] = insert(kth(arr[u]), 1, s, root[f]);
			deep[u] = deep[f] + 1;
			stjump[u][0] = f;
			for (int p = 1; p < MAXP; p++) {
				stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
			}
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

int lca(int a, int b) {
	if (deep[a] < deep[b]) {
		int tmp = a;
		a = b;
		b = tmp;
	}
	for (int p = MAXP - 1; p >= 0; p--) {
		if (deep[stjump[a][p]] >= deep[b]) {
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

long long kth(int u, int v, int k) {
	int lcaNode = lca(u, v);
	int i = query(k, 1, s, root[u], root[v], root[lcaNode], root[stjump[lcaNode][0]]);
	return sorted[i];
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	init();
	prepare();
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs2(); // 使用迭代版防止爆栈
	long long lastAns = 0;
	for (int i = 1, u, v, k; i <= m; i++) {
		long long givenU;
		std::cin >> givenU >> v >> k;
		u = (int) (givenU ^ lastAns);
		lastAns = kth(u, v, k);
		std::cout << lastAns << "\n";
	}
	return 0;
}

#endif