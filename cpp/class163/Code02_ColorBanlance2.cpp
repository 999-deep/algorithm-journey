// 颜色平衡的子树（迭代版）
// 一共有n个节点，编号1~n，给定每个节点的颜色值和父亲节点编号
// 输入保证所有节点一定组成一棵树，并且1号节点是树头
// 如果一棵子树中，存在的每种颜色的节点个数都相同，这棵子树叫颜色平衡树
// 打印整棵树中有多少个子树是颜色平衡树
// 1 <= n、颜色值 <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P9233
//
// 对应 Java 文件 : class163/Code02_ColorBanlance2.java（迭代版）
// Java 注释原话：不会改迭代版，去看讲解118，dfs 从递归版改迭代版
//
// 手写栈的两个套路，跟讲解 118 一样：
//   stack1 (u, edge)       —— 给 dfs1 / effect / cancel 用
//   stack2 (u, keep, edge) —— 给 dfs2 用，因为 dfs2 比普通 dfs 多一个 keep 参数
// 栈里那个 edge 是「回溯标记」：
//   还没开始处理孩子        -> 用一个不可能的值当起点
//   正在处理第 i 个孩子     -> 存第 i 个孩子的编号
//   孩子都处理完了          -> 存 0，弹出来时就执行「归」的那一段
// 本文件用 1 基下标模拟 Java 的链式前向星指针，所以栈里存的是 g[u] 的下标 + 1，
// 0 表示没有下一个孩子

/*<tests>
case 1:
5
1 0
1 1
2 1
2 2
1 2
----
3
</tests>*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200001;

struct Code02_ColorBanlance2 {

	int n = 0;

	vector<int> color;
	vector<vector<int>> g;

	vector<int> siz, son;
	vector<int> colorCnt, colorNum;
	int ans = 0;

	// stack1[u][0] = 节点，stack1[u][1] = 边指针
	vector<array<int, 2>> stack1;
	int size1 = 0, cur1 = 0, edge1 = 0;

	// stack2[u][0] = 节点，[1] = keep，[2] = 边指针
	vector<array<int, 3>> stack2;
	int size2 = 0, cur2 = 0, keep2 = 0, edge2 = 0;

	void init(int n_) {
		n = n_;
		color.assign(n + 1, 0);
		g.assign(n + 1, vector<int>());
		siz.assign(n + 1, 0);
		son.assign(n + 1, 0);
		colorCnt.assign(MAXN, 0);
		colorNum.assign(n + 2, 0);
		stack1.assign(n + 2, {0, 0});
		stack2.assign(n + 2, {0, 0, 0});
		size1 = size2 = 0;
		ans = 0;
	}

	void addEdge(int u, int v) {
		g[u].push_back(v);
	}

	void push1(int u, int e) {
		stack1[size1][0] = u;
		stack1[size1][1] = e;
		size1++;
	}

	void pop1() {
		--size1;
		cur1 = stack1[size1][0];
		edge1 = stack1[size1][1];
	}

	void push2(int u, int k, int e) {
		stack2[size2][0] = u;
		stack2[size2][1] = k;
		stack2[size2][2] = e;
		size2++;
	}

	void pop2() {
		--size2;
		cur2 = stack2[size2][0];
		keep2 = stack2[size2][1];
		edge2 = stack2[size2][2];
	}

	// 取当前节点的下一个孩子指针：edge 为 0 表示从头开始，否则往后挪一格
	// 返回 0 表示孩子已经遍历完
	static int nextEdge(const vector<vector<int>> &g, int u, int edge) {
		int deg = (int)g[u].size();
		if (edge == 0) {
			return deg == 0 ? 0 : 1;
		}
		return edge < deg ? edge + 1 : 0;
	}

	void dfs1(int u) {
		size1 = 0;
		push1(u, 0);
		while (size1 > 0) {
			pop1();
			if (edge1 == 0) {
				siz[cur1] = 1;
			}
			edge1 = nextEdge(g, cur1, edge1);
			if (edge1 != 0) {
				push1(cur1, edge1);
				push1(g[cur1][edge1 - 1], 0);
			} else {
				for (int v : g[cur1]) {
					siz[cur1] += siz[v];
					if (son[cur1] == 0 || siz[son[cur1]] < siz[v]) {
						son[cur1] = v;
					}
				}
			}
		}
	}

	void effect(int root) {
		size1 = 0;
		push1(root, 0);
		while (size1 > 0) {
			pop1();
			if (edge1 == 0) {
				colorCnt[color[cur1]]++;
				colorNum[colorCnt[color[cur1]] - 1]--;
				colorNum[colorCnt[color[cur1]]]++;
			}
			edge1 = nextEdge(g, cur1, edge1);
			if (edge1 != 0) {
				push1(cur1, edge1);
				push1(g[cur1][edge1 - 1], 0);
			}
		}
	}

	void cancel(int root) {
		size1 = 0;
		push1(root, 0);
		while (size1 > 0) {
			pop1();
			if (edge1 == 0) {
				colorCnt[color[cur1]]--;
				colorNum[colorCnt[color[cur1]] + 1]--;
				colorNum[colorCnt[color[cur1]]]++;
			}
			edge1 = nextEdge(g, cur1, edge1);
			if (edge1 != 0) {
				push1(cur1, edge1);
				push1(g[cur1][edge1 - 1], 0);
			}
		}
	}

	// 迭代版的 dfs2，用 edge2 标记一个节点的不同阶段
	// edge2 == -1，表示第一次来到当前节点，接下来依次处理轻儿子的子树
	// edge2 > 0，表示正在依次处理轻儿子的子树
	// edge2 == 0，表示处理完了所有轻儿子的子树，接下来处理重儿子的子树
	// edge2 == -2，表示处理完了重儿子的子树，轮到启发式合并了
	void dfs2(int u, int keep) {
		size2 = 0;
		push2(u, keep, -1);
		while (size2 > 0) {
			pop2();
			if (edge2 != -2) {
				if (edge2 == -1) {
					edge2 = g[cur2].empty() ? 0 : 1;
				} else {
					int deg = (int)g[cur2].size();
					edge2 = edge2 < deg ? edge2 + 1 : 0;
				}
				if (edge2 > 0) {
					push2(cur2, keep2, edge2);
					int v = g[cur2][edge2 - 1];
					if (v != son[cur2]) {
						push2(v, 0, -1);
					}
				} else {
					push2(cur2, keep2, -2);
					if (son[cur2] != 0) {
						push2(son[cur2], 1, -1);
					}
				}
			} else {
				colorCnt[color[cur2]]++;
				colorNum[colorCnt[color[cur2]] - 1]--;
				colorNum[colorCnt[color[cur2]]]++;
				for (int v : g[cur2]) {
					if (v != son[cur2]) {
						effect(v);
					}
				}
				if (colorCnt[color[cur2]] * colorNum[colorCnt[color[cur2]]] == siz[cur2]) {
					ans++;
				}
				if (keep2 == 0) {
					cancel(cur2);
				}
			}
		}
	}

	void solve() {
		cin >> n;
		init(n);
		for (int i = 1, father; i <= n; i++) {
			cin >> color[i] >> father;
			if (i != 1) {
				addEdge(father, i);
			}
		}
		dfs1(1);
		dfs2(1, 0);
		cout << ans << "\n";
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	Code02_ColorBanlance2().solve();
	return 0;
}
