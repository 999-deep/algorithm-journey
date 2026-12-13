// ============================================================
// 第 119 集【扩展】树上问题专题2-树上倍增和LCA-下  ·  Code01_EmergencyAssembly2
// 题目：紧急集合（洛谷 P4281）
//   n 个点的树，m 次询问 (a,b,c)，三个人各自走到树上同一点集合，
//   求总花费金币最少的集合点编号与最少总花费（每条边 1 金币）。
// 题目链接：https://www.luogu.com.cn/problem/P4281
// 原文件  ：src/class119/Code01_EmergencyAssembly2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_EmergencyAssembly2.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 紧急集合
// 一共有n个节点，编号1 ~ n，一定有n-1条边连接形成一颗树
// 从一个点到另一个点的路径上有几条边，就需要耗费几个金币
// 每条查询(a, b, c)表示有三个人分别站在a、b、c点上
// 他们想集合在树上的某个点，并且想花费的金币总数最少
// 一共有m条查询，打印m个答案
// 1 <= n <= 5 * 10^5
// 1 <= m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4281
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：原 java 文件的正文就是下面这段被整体注释掉的 C++ 代码，
// 这里按规范把它还原成可编译的 C++ 实现，逻辑一行未改：
// 只把全局数组收进 struct 做静态成员，把 (long) 改成 (long long)，
// 其余函数名、变量名、结构完全保持原样。

struct Code01_EmergencyAssembly2 {

	static const int MAXN = 500001;

	static const int LIMIT = 19;

	inline static int power;

	inline static int head[MAXN];

	inline static int edgeNext[MAXN << 1];

	inline static int edgeTo[MAXN << 1];

	inline static int cnt;

	inline static int deep[MAXN];

	inline static int stjump[MAXN][LIMIT];

	inline static int togather;

	inline static long long cost;

	static int log2(int n) {
		int ans = 0;
		while ((1 << ans) <= (n >> 1)) {
			ans++;
		}
		return ans;
	}

	static void build(int n) {
		power = log2(n);
		cnt = 1;
		memset(head + 1, 0, n * sizeof(int));
	}

	static void addEdge(int u, int v) {
		edgeNext[cnt] = head[u];
		edgeTo[cnt] = v;
		head[u] = cnt++;
	}

	static void dfs(int u, int f) {
		deep[u] = deep[f] + 1;
		stjump[u][0] = f;
		for (int p = 1; p <= power; p++) {
			stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
		}
		for (int e = head[u]; e != 0; e = edgeNext[e]) {
			if (edgeTo[e] != f) {
				dfs(edgeTo[e], u);
			}
		}
	}

	static int lca(int a, int b) {
		if (deep[a] < deep[b]) {
			swap(a, b);
		}
		for (int p = power; p >= 0; p--) {
			if (deep[stjump[a][p]] >= deep[b]) {
				a = stjump[a][p];
			}
		}
		if (a == b) {
			return a;
		}
		for (int p = power; p >= 0; p--) {
			if (stjump[a][p] != stjump[b][p]) {
				a = stjump[a][p];
				b = stjump[b][p];
			}
		}
		return stjump[a][0];
	}

	static void compute(int a, int b, int c) {
		// 来自对结构关系的深入分析，课上重点解释
		int h1 = lca(a, b), h2 = lca(a, c), h3 = lca(b, c);
		int high = h1 != h2 ? (deep[h1] < deep[h2] ? h1 : h2) : h1;
		int low = h1 != h2 ? (deep[h1] > deep[h2] ? h1 : h2) : h3;
		togather = low;
		cost = (long long) deep[a] + deep[b] + deep[c] - deep[high] * 2 - deep[low];
	}

};

#ifndef NO_MAIN
int main() {
	int n, m;
	scanf("%d %d", &n, &m);
	Code01_EmergencyAssembly2::build(n);
	for (int i = 1, u, v; i < n; i++) {
		scanf("%d %d", &u, &v);
		Code01_EmergencyAssembly2::addEdge(u, v);
		Code01_EmergencyAssembly2::addEdge(v, u);
	}
	Code01_EmergencyAssembly2::dfs(1, 0);
	for (int i = 1, a, b, c; i <= m; i++) {
		scanf("%d %d %d", &a, &b, &c);
		Code01_EmergencyAssembly2::compute(a, b, c);
		printf("%d %lld\n", Code01_EmergencyAssembly2::togather, Code01_EmergencyAssembly2::cost);
	}
	return 0;
}
#endif
