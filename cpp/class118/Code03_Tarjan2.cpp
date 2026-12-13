// ============================================================
// 第 118 集【扩展】树上问题专题1-树上倍增和LCA-上  ·  Code03_Tarjan2
// 题目：最近公共祖先 LCA（洛谷 P3379 【模板】最近公共祖先（LCA））
//   与 Code03_Tarjan1 同一套 tarjan 思路，把三个递归（find、tarjan）
//   全部改成等价的迭代版，深链也不会爆栈。
// 题目链接：https://www.luogu.com.cn/problem/P3379
// 原文件  ：src/class118/Code03_Tarjan2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Tarjan2.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// tarjan算法解法迭代版
// 测试链接 : https://www.luogu.com.cn/problem/P3379
// 所有递归函数一律改成等义的迭代版
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有用例
struct Code03_Tarjan2 {

	static const int MAXN = 500001;

	inline static int headEdge[MAXN];

	inline static int edgeNext[MAXN << 1];

	inline static int edgeTo[MAXN << 1];

	inline static int tcnt;

	inline static int headQuery[MAXN];

	inline static int queryNext[MAXN << 1];

	inline static int queryTo[MAXN << 1];

	inline static int queryIndex[MAXN << 1];

	inline static int qcnt;

	inline static bool visited[MAXN];

	inline static int father[MAXN];

	inline static int ans[MAXN];

	static void build(int n) {
		tcnt = qcnt = 1;
		fill(headEdge + 1, headEdge + n + 1, 0);
		fill(headQuery + 1, headQuery + n + 1, 0);
		fill(visited + 1, visited + n + 1, false);
		for (int i = 1; i <= n; i++) {
			father[i] = i;
		}
	}

	static void addEdge(int u, int v) {
		edgeNext[tcnt] = headEdge[u];
		edgeTo[tcnt] = v;
		headEdge[u] = tcnt++;
	}

	static void addQuery(int u, int v, int i) {
		queryNext[qcnt] = headQuery[u];
		queryTo[qcnt] = v;
		queryIndex[qcnt] = i;
		headQuery[u] = qcnt++;
	}

	// 为了实现迭代版而准备的栈
	inline static int stack[MAXN];

	// 并查集找头节点迭代版
	static int find(int i) {
		int size = 0;
		while (i != father[i]) {
			stack[size++] = i;
			i = father[i];
		}
		while (size > 0) {
			father[stack[--size]] = i;
		}
		return i;
	}

	// 为了实现迭代版而准备的栈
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

	// 为了容易改成迭代版，修改一下递归版
	static void tarjan(int u, int f) {
		visited[u] = true;
		for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
			v = edgeTo[e];
			if (v != f) {
				tarjan(v, u);
				// 注意这里，注释了一行
//				father[v] = u;
			}
		}
		for (int e = headQuery[u], v; e != 0; e = queryNext[e]) {
			v = queryTo[e];
			if (visited[v]) {
				ans[queryIndex[e]] = find(v);
			}
		}
		// 注意这里，增加了一行
		father[u] = f;
	}

	// tarjan算法迭代版，根据上面的递归版改写
	static void tarjan(int root) {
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
				visited[u] = true;
				e = headEdge[u];
			} else {
				e = edgeNext[e];
			}
			if (e != 0) {
				push(u, f, e);
				if (edgeTo[e] != f) {
					push(edgeTo[e], u, -1);
				}
			} else {
				// e == 0代表u后续已经没有边需要处理了
				for (int q = headQuery[u], v; q != 0; q = queryNext[q]) {
					v = queryTo[q];
					if (visited[v]) {
						ans[queryIndex[q]] = find(v);
					}
				}
				father[u] = f;
			}
		}
	}

};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m, root;
	if (!(cin >> n >> m >> root)) return 0;
	Code03_Tarjan2::build(n);
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		Code03_Tarjan2::addEdge(u, v);
		Code03_Tarjan2::addEdge(v, u);
	}
	for (int i = 1, u, v; i <= m; i++) {
		cin >> u >> v;
		Code03_Tarjan2::addQuery(u, v, i);
		Code03_Tarjan2::addQuery(v, u, i);
	}
	Code03_Tarjan2::tarjan(root);
	for (int i = 1; i <= m; i++) {
		cout << Code03_Tarjan2::ans[i] << '\n';
	}
	return 0;
}
#endif