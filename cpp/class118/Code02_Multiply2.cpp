// ============================================================
// 第 118 集【扩展】树上问题专题1-树上倍增和LCA-上  ·  Code02_Multiply2
// 题目：最近公共祖先 LCA（洛谷 P3379 【模板】最近公共祖先（LCA））
//   与 Code02_Multiply1 是同一道题的同一套倍增思路，区别只在
//   dfs 从递归改成等价的迭代版（ufe 三元组栈），避免深链爆栈。
// 题目链接：https://www.luogu.com.cn/problem/P3379
// 原文件  ：src/class118/Code02_Multiply2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Multiply2.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 树上倍增解法迭代版
// 测试链接 : https://www.luogu.com.cn/problem/P3379
// 所有递归函数一律改成等义的迭代版
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有用例
struct Code02_Multiply2 {

	static const int MAXN = 500001;

	static const int LIMIT = 20;

	inline static int power;

	static int log2(int n) {
		int ans = 0;
		while ((1 << ans) <= (n >> 1)) {
			ans++;
		}
		return ans;
	}

	inline static int cnt;

	inline static int head[MAXN];

	inline static int next[MAXN << 1];

	inline static int to[MAXN << 1];

	inline static int stjump[MAXN][LIMIT];

	inline static int deep[MAXN];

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

	// dfs迭代版
	// ufe是为了实现迭代版而准备的栈
	inline static int ufe[MAXN][3];

	inline static int stackSize, u, f, e;

	static void push(int u, int f, int e) {
		ufe[stackSize][0] = u;
		ufe[stackSize][1] = f;
		ufe[stackSize][2] = e;
		stackSize++;
	}

	static void pop() {
		--stackSize;
		u = ufe[stackSize][0];
		f = ufe[stackSize][1];
		e = ufe[stackSize][2];
	}

	static void dfs(int root) {
		stackSize = 0;
		// 栈里存放三个信息
		// u : 当前处理的点
		// f : 当前点u的父节点
		// e : 处理到几号边了
		// 如果e==-1，表示之前没有处理过u的任何边
		// 如果e==0，表示u的边都已经处理完了
		push(root, 0, -1);
		while (stackSize > 0) {
			pop();
			if (e == -1) {
				deep[u] = deep[f] + 1;
				stjump[u][0] = f;
				for (int p = 1; p <= power; p++) {
					stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
				}
				e = head[u];
			} else {
				e = next[e];
			}
			if (e != 0) {
				push(u, f, e);
				if (to[e] != f) {
					push(to[e], u, -1);
				}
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
	Code02_Multiply2::build(n);
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		Code02_Multiply2::addEdge(u, v);
		Code02_Multiply2::addEdge(v, u);
	}
	Code02_Multiply2::dfs(root);
	for (int i = 1, a, b; i <= m; i++) {
		cin >> a >> b;
		cout << Code02_Multiply2::lca(a, b) << '\n';
	}
	return 0;
}
#endif