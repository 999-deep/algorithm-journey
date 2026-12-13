// ============================================================
// 第 118 集【扩展】树上问题专题1-树上倍增和LCA-上  ·  Code01_KthAncestor
// 题目：树节点的第 K 个祖先（LeetCode 1483）
//   树上 n 个节点编号 0 ~ n-1，parent[i] 是节点 i 的父节点，根是 0。
//   getKthAncestor(i, k) 返回 i 往上跳 k 步到达的节点编号，不存在返回 -1。
// 题目链接：https://leetcode.cn/problems/kth-ancestor-of-a-tree-node/
// 原文件  ：src/class118/Code01_KthAncestor.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_KthAncestor.cpp -o Code01
// 提交 LeetCode 时：把内层 struct TreeAncestor 提出来、改名 Solution 即可
//   （构造函数保持 TreeAncestor(int n, vector<int>& parent) 的语义）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 树节点的第K个祖先
// 树上有n个节点，编号0 ~ n-1，树的结构用parent数组代表
// 其中parent[i]是节点i的父节点，树的根节点是编号为0
// 树节点i的第k个祖先节点，是从节点i开始往上跳k步所来到的节点
// 实现TreeAncestor类
// TreeAncestor(int n, int[] parent) : 初始化
// getKthAncestor(int i, int k) : 返回节点i的第k个祖先节点，不存在返回-1
// 测试链接 : https://leetcode.cn/problems/kth-ancestor-of-a-tree-node/
// 保留原 Java 类名 Code01_KthAncestor；原 Java 里的 TreeAncestor 是内层类，
// 这里同样保留成内层 struct，两个名字都不改。
struct Code01_KthAncestor {

	// LeetCode 的题目类就是这一个
	struct TreeAncestor {

		static const int MAXN = 50001;

		static const int LIMIT = 16;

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

		inline static int next[MAXN];

		inline static int to[MAXN];

		inline static int cnt;

		// deep[i] : 节点i在第几层
		inline static int deep[MAXN];

		// stjump[i][p] : 节点i往上跳2的p次方步，到达的节点编号
		inline static int stjump[MAXN][LIMIT];

		TreeAncestor(int n, const vector<int>& parent) {
			power = log2(n);
			cnt = 1;
			// Arrays.fill(head, 0, n, 0) 等价写法
			fill(head, head + n, 0);
			for (int i = 1; i < (int) parent.size(); i++) {
				addEdge(parent[i], i);
			}
			dfs(0, 0);
		}

		static void addEdge(int u, int v) {
			next[cnt] = head[u];
			to[cnt] = v;
			head[u] = cnt++;
		}

		// 当前来到i节点，i节点父亲节点是f
		static void dfs(int i, int f) {
			if (i == 0) {
				deep[i] = 1;
			} else {
				deep[i] = deep[f] + 1;
			}
			stjump[i][0] = f;
			for (int p = 1; p <= power; p++) {
				stjump[i][p] = stjump[stjump[i][p - 1]][p - 1];
			}
			for (int e = head[i]; e != 0; e = next[e]) {
				dfs(to[e], i);
			}
		}

		int getKthAncestor(int i, int k) {
			if (deep[i] <= k) {
				return -1;
			}
			// s是想要去往的层数
			int s = deep[i] - k;
			for (int p = power; p >= 0; p--) {
				if (deep[stjump[i][p]] >= s) {
					i = stjump[i][p];
				}
			}
			return i;
		}

	};

};

// LeetCode 模式，原 Java 没有 main，这里只留一个手动自测入口
#ifndef NO_MAIN
int main() {
	int n;
	if (!(cin >> n)) return 0;
	vector<int> parent(n, -1);
	for (int i = 0; i < n; i++) {
		cin >> parent[i];
	}
	Code01_KthAncestor::TreeAncestor obj(n, parent);
	int q;
	if (!(cin >> q)) return 0;
	for (int t = 1, i, k; t <= q; t++) {
		cin >> i >> k;
		cout << obj.getKthAncestor(i, k) << '\n';
	}
	return 0;
}
#endif