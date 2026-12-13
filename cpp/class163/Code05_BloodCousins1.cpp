// 表亲数量，java版
// 一共有n个节点，编号1~n，给定每个节点的父亲节点编号，父亲节点为0，说明当前节点是某棵树的头
// 注意，n个节点组成的是森林结构，可能有若干棵树
// 一共有m条查询，每条查询 x k，含义如下
// 如果x往上走k的距离，没有祖先节点，打印0
// 如果x往上走k的距离，能找到祖先节点a，那么从a往下走k的距离，除了x之外，可能还有其他节点
// 这些节点叫做x的k级表亲，打印这个表亲的数量
// 1 <= n、m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF208E
// 测试链接 : https://codeforces.com/problemset/problem/208/E
//
// C++ 移植说明：
// 1）next 与 std::next 同名，本文件里叫 nextg / nextq，本来就不冲突，保持原名
// 2）Java 的 StreamTokenizer 换成 cin（关同步）
// 3）清空动作集中到 init()，main 和 tests.cpp 显式调用（stjump 也要清，倍增表靠 0 号节点兜底）
// 4）dfs1 / dfs2 / effect / cancel 都是递归，深链要加 -Wl,--stack,268435456
// 5）查询先倍增跳到 k 级祖先，把问题挂到祖先头上；答案要减 1（把自己去掉）

#include <iostream>
#include <cstring>

const int MAXN = 100001;
const int MAXP = 20;
int n, m;
bool root[MAXN];

// 链式前向星
int headg[MAXN];
int nextg[MAXN];
int tog[MAXN];
int cntg;

// 问题列表
int headq[MAXN];
int nextq[MAXN];
int ansiq[MAXN];
int kq[MAXN];
int cntq;

// 树链剖分
int siz[MAXN];
int dep[MAXN];
int son[MAXN];
int stjump[MAXN][MAXP];

// 树上启发式合并
int depCnt[MAXN];
int ans[MAXN];

void addEdge(int u, int v) {
	nextg[++cntg] = headg[u];
	tog[cntg] = v;
	headg[u] = cntg;
}

void addQuestion(int u, int i, int k) {
	nextq[++cntq] = headq[u];
	ansiq[cntq] = i;
	kq[cntq] = k;
	headq[u] = cntq;
}

void dfs1(int u, int fa) {
	siz[u] = 1;
	dep[u] = dep[fa] + 1;
	stjump[u][0] = fa;
	for (int p = 1; p < MAXP; p++) {
		stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
	}
	for (int e = headg[u]; e > 0; e = nextg[e]) {
		dfs1(tog[e], u);
	}
	for (int e = headg[u], v; e > 0; e = nextg[e]) {
		v = tog[e];
		siz[u] += siz[v];
		if (son[u] == 0 || siz[son[u]] < siz[v]) {
			son[u] = v;
		}
	}
}

int kAncestor(int u, int k) {
	for (int p = MAXP - 1; p >= 0; p--) {
		if (k >= (1 << p)) {
			k -= (1 << p);
			u = stjump[u][p];
		}
	}
	return u;
}

void effect(int u) {
	depCnt[dep[u]]++;
	for (int e = headg[u]; e > 0; e = nextg[e]) {
		effect(tog[e]);
	}
}

void cancel(int u) {
	depCnt[dep[u]]--;
	for (int e = headg[u]; e > 0; e = nextg[e]) {
		cancel(tog[e]);
	}
}

void dfs2(int u, int keep) {
	for (int e = headg[u], v; e > 0; e = nextg[e]) {
		v = tog[e];
		if (v != son[u]) {
			dfs2(v, 0);
		}
	}
	if (son[u] != 0) {
		dfs2(son[u], 1);
	}
	depCnt[dep[u]]++;
	for (int e = headg[u], v; e > 0; e = nextg[e]) {
		v = tog[e];
		if (v != son[u]) {
			effect(v);
		}
	}
	for (int i = headq[u]; i > 0; i = nextq[i]) {
		ans[ansiq[i]] = depCnt[dep[u] + kq[i]];
	}
	if (keep == 0) {
		cancel(u);
	}
}

// 多组复用：把上一组留下的状态清干净
void init() {
	cntg = 0;
	cntq = 0;
	std::memset(root, 0, sizeof(root));
	std::memset(headg, 0, sizeof(headg));
	std::memset(nextg, 0, sizeof(nextg));
	std::memset(tog, 0, sizeof(tog));
	std::memset(headq, 0, sizeof(headq));
	std::memset(nextq, 0, sizeof(nextq));
	std::memset(ansiq, 0, sizeof(ansiq));
	std::memset(kq, 0, sizeof(kq));
	std::memset(siz, 0, sizeof(siz));
	std::memset(dep, 0, sizeof(dep));
	std::memset(son, 0, sizeof(son));
	std::memset(stjump, 0, sizeof(stjump));
	std::memset(depCnt, 0, sizeof(depCnt));
	std::memset(ans, 0, sizeof(ans));
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	for (int i = 1, father; i <= n; i++) {
		std::cin >> father;
		if (father == 0) {
			root[i] = true;
		} else {
			addEdge(father, i);
		}
	}
	for (int i = 1; i <= n; i++) {
		if (root[i]) {
			dfs1(i, 0);
		}
	}
	std::cin >> m;
	for (int i = 1, u, k, kfather; i <= m; i++) {
		std::cin >> u >> k;
		kfather = kAncestor(u, k);
		if (kfather != 0) {
			addQuestion(kfather, i, k);
		}
	}
	for (int i = 1; i <= n; i++) {
		if (root[i]) {
			dfs2(i, 0);
		}
	}
	for (int i = 1; i <= m; i++) {
		if (ans[i] == 0) {
			std::cout << "0 ";
		} else {
			std::cout << (ans[i] - 1) << " ";
		}
	}
	std::cout << "\n";
	return 0;
}

#endif