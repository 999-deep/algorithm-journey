// ============================================================
// 第 118 集【扩展】树上问题专题1-树上倍增和LCA-上  ·  Code02_Multiply1
// 题目：最近公共祖先 LCA（洛谷 P3379 【模板】最近公共祖先（LCA））
//   给定 n 个点、n-1 条边的树和根 root，m 次询问 a、b 的 LCA。
// 题目链接：https://www.luogu.com.cn/problem/P3379
// 原文件  ：src/class118/Code02_Multiply1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Multiply1.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 树上倍增解法
// 测试链接 : https://www.luogu.com.cn/problem/P3379
// 提交以下的code，提交时请把类名改成"Main"
// C++这么写能通过，java会因为递归层数太多而爆栈
// java能通过的写法参考本节课Code02_Multiply2文件
// 备注（C++ 实测）：w64devkit 默认线程栈只有 2MB，50 万点的链在本地仍会爆栈，
// 提交到洛谷时 C++ 的栈由评测机给（且本题递归版可通过），本地想跑长链请加
// -Wl,--stack=268435456，或直接用 Code02_Multiply2 的迭代版。
struct Code02_Multiply1 {

	static const int MAXN = 500001;

	static const int LIMIT = 20;

	// 根据节点个数n，计算出2的几次方就够用了
	inline static int power;

	static int log2(int n) {
		int ans = 0;
		while ((1 << ans) <= (n >> 1)) {
			ans++;
		}
		return ans;
	}

	// 链式前向星建图
	inline static int head[MAXN];

	inline static int next[MAXN << 1];

	inline static int to[MAXN << 1];

	inline static int cnt;

	// deep[i] : 节点i在第几层
	inline static int deep[MAXN];

	// stjump[i][p] : 节点i往上跳2的p次方步，到达的节点编号
	inline static int stjump[MAXN][LIMIT];

	static void build(int n) {
		power = log2(n);
		cnt = 1;
		fill(head + 1, head + n + 1, 0);
	}

	static void addEdge(int u, int v) {
		next[cnt] = head[u];
		to[cnt] = v;
		head[u] = cnt++;
	}

	// dfs递归版
	// 一般来说都这么写，但是本题附加的测试数据很毒
	// java这么写就会因为递归太深而爆栈，c++这么写就能通过
	static void dfs(int u, int f) {
		deep[u] = deep[f] + 1;
		stjump[u][0] = f;
		for (int p = 1; p <= power; p++) {
			stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
		}
		for (int e = head[u]; e != 0; e = next[e]) {
			if (to[e] != f) {
				dfs(to[e], u);
			}
		}
	}

	static int lca(int a, int b) {
		if (deep[a] < deep[b]) {
			int tmp = a;
			a = b;
			b = tmp;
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

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m, root;
	if (!(cin >> n >> m >> root)) return 0;
	Code02_Multiply1::build(n);
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		Code02_Multiply1::addEdge(u, v);
		Code02_Multiply1::addEdge(v, u);
	}
	Code02_Multiply1::dfs(root, 0);
	for (int i = 1, a, b; i <= m; i++) {
		cin >> a >> b;
		cout << Code02_Multiply1::lca(a, b) << '\n';
	}
	return 0;
}
#endif