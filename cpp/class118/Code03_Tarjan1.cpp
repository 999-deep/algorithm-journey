// ============================================================
// 第 118 集【扩展】树上问题专题1-树上倍增和LCA-上  ·  Code03_Tarjan1
// 题目：最近公共祖先 LCA（洛谷 P3379 【模板】最近公共祖先（LCA））
//   tarjan + 并查集的离线解法：把每条询问挂到两个端点上，
//   一次 DFS 边回溯边合并，回溯到 u 时 u 的子树已并成一个集合。
// 题目链接：https://www.luogu.com.cn/problem/P3379
// 原文件  ：src/class118/Code03_Tarjan1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Tarjan1.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// tarjan算法解法
// 测试链接 : https://www.luogu.com.cn/problem/P3379
// 提交以下的code，提交时请把类名改成"Main"
// C++这么写能通过，java会因为递归层数太多而爆栈
// java能通过的写法参考本节课Code03_Tarjan2文件
// 备注（C++ 实测）：w64devkit 默认线程栈 2MB，50 万点的链在本地仍会爆栈，
// 本地跑长链请加 -Wl,--stack=268435456，或直接用 Code03_Tarjan2 的迭代版。
struct Code03_Tarjan1 {

	static const int MAXN = 500001;

	// 链式前向星建图
	inline static int headEdge[MAXN];

	inline static int edgeNext[MAXN << 1];

	inline static int edgeTo[MAXN << 1];

	inline static int tcnt;

	// 每个节点有哪些查询，也用链式前向星方式存储
	inline static int headQuery[MAXN];

	inline static int queryNext[MAXN << 1];

	inline static int queryTo[MAXN << 1];

	// 问题的编号，一旦有答案可以知道填写在哪
	inline static int queryIndex[MAXN << 1];

	inline static int qcnt;

	// 某个节点是否访问过
	inline static bool visited[MAXN];

	// 并查集
	inline static int father[MAXN];

	// 收集的答案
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

	// 并查集找头节点递归版
	// 一般来说都这么写，但是本题附加的测试数据很毒
	// java这么写就会因为递归太深而爆栈，C++这么写就能通过
	static int find(int i) {
		if (i != father[i]) {
			father[i] = find(father[i]);
		}
		return father[i];
	}

	// tarjan算法递归版
	// 一般来说都这么写，但是本题附加的测试数据很毒
	// java这么写就会因为递归太深而爆栈，C++这么写就能通过
	static void tarjan(int u, int f) {
		visited[u] = true;
		for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
			v = edgeTo[e];
			if (v != f) {
				tarjan(v, u);
				father[v] = u;
			}
		}
		for (int e = headQuery[u], v; e != 0; e = queryNext[e]) {
			v = queryTo[e];
			if (visited[v]) {
				ans[queryIndex[e]] = find(v);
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
	Code03_Tarjan1::build(n);
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		Code03_Tarjan1::addEdge(u, v);
		Code03_Tarjan1::addEdge(v, u);
	}
	for (int i = 1, u, v; i <= m; i++) {
		cin >> u >> v;
		Code03_Tarjan1::addQuery(u, v, i);
		Code03_Tarjan1::addQuery(v, u, i);
	}
	Code03_Tarjan1::tarjan(root, 0);
	for (int i = 1; i <= m; i++) {
		cout << Code03_Tarjan1::ans[i] << '\n';
	}
	return 0;
}
#endif